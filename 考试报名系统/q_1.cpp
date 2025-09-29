#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <sstream>
#include <iomanip>
using namespace std;

class LinkedList 
{
private:
	class Node
	{
	public:
		int stuNum;
		char name[100];
		char gender[10];
		int age;
		char applyMajor[100];

		Node* next;

		Node(int num, const char* nm, const char* g, int a, const char* major)
			: stuNum(num), age(a), next(nullptr)
		{
			strcpy(name, nm);
			strcpy(gender, g);
			strcpy(applyMajor, major);
		}
	};

	Node* head;

public:
	LinkedList(): head(nullptr){}
	~LinkedList();

	void Insert(int stuNum, const char* name, const char* gender, int age, const char* applyMajor, int pos = -1);
	Node* Found(int stuNum) const;
	void Delete(int stuNum);
	void PrintList(Node* node = nullptr) const;
	int CountNodes() const;
	void UpdateNode(int stuNum, int newStuNum, const char* name, const char* gender, int age, const char* applyMajor);
	void CountContent(const char* countType, const char* content);
};

LinkedList::~LinkedList()
{
	Node* temp = head;
	while (temp)
	{
		Node* needDelete = temp;
		temp = temp->next;
		delete needDelete;
	}
}

// 默认情况下为尾插操作，给定pos时为特定位置插入
void LinkedList::Insert(int stuNum, const char* name, const char* gender, int age, const char* applyMajor, int pos) // pos默认为-1
{
	Node* newNode = new Node(stuNum, name, gender, age, applyMajor);
	if (!head) // head为空指针（链表为空）
	{
		head = newNode;
	}
	else if (pos == -1) // 未指定插入位置时，按尾部插入逻辑
	{
		Node* temp = head;
		while (temp->next)
		{
			temp = temp->next; // 找到最后一个有内容节点
		}
		temp->next = newNode;
	}
	else if (pos == 1)
	{
		newNode->next = head;
		head = newNode;
	}
	else // 插入到指定位置
	{
		Node* temp = head;
		int i = 1;

		// 找到插入位置的前一个节点
		while (temp->next && i + 1 < pos)
		{
			temp = temp->next;
			i++;
		} // 循环结束的可能情况：1.temp为空(超过了链表的实际范围) 2.i+1=pos(检索到了插入位置)

		newNode->next = temp->next;
		temp->next = newNode;
	}
}

// 按考号查找信息
LinkedList::Node* LinkedList::Found(int stuNum) const
{
	Node* temp = head;
	while (temp)
	{
		if (temp->stuNum == stuNum)
		{
			return temp;
		}
		temp = temp->next;
	}
	return nullptr;
}

// 按考号删除信息
void LinkedList::Delete(int stuNum)
{
	if (!head) // 检查 head 是否为空
	{
		return; 
	}
	// 若删除的是头节点
	if (head->stuNum == stuNum)
	{
		Node* temp = head; // 将原头节点的地址保存到temp，再通过delete来释放原头节点所占内存
		head = head->next;
		delete temp;
		return;
	}
	// 非头节点时需要先查找要删除节点的前一个节点
	Node* temp = head;
	while (temp->next && temp->next->stuNum != stuNum)
	{
		temp = temp->next;
	}
	if (temp->next) // 找到了stuNum对应的节点(temp->next)
	{
		Node* needDelete = temp->next;
		temp->next = needDelete->next; // needDelete->next就相当于temp->next->next
		delete needDelete;
	}
	//else{} 未找到的情况
}

// 通过默认参数同时实现打印某一结点或打印整个链表
void LinkedList::PrintList(Node* node) const
{
	cout << endl;
	cout << left;
	cout << "========================================" << endl;
	cout << "考号    姓名    性别    年龄    报考类别" << endl;

	if (node)
	{
		cout << setw(8) << node->stuNum << setw(8) << node->name << setw(8) << node->gender
			<< setw(8) << node->age << node->applyMajor << endl;
	}
	else
	{
		Node* temp = head;
		while (temp)
		{
			cout << setw(8) << temp->stuNum << setw(8) << temp->name << setw(8) << temp->gender
				<< setw(8) << temp->age << temp->applyMajor << endl;
			temp = temp->next;
		}
	}
	cout << "========================================" << endl;
	cout << endl;
}

// GetSize
int LinkedList::CountNodes() const
{
	int count = 0;
	Node* temp = head;
	while (temp)
	{
		count++;
		temp = temp->next;
	}

	return count;
}

void LinkedList::UpdateNode(int stuNum, int newStuNum, const char* name, const char* gender, int age, const char* applyMajor)
{
	Node* toChangeNode = Found(stuNum);
	if (!toChangeNode)
	{
		return;
	}
	toChangeNode->stuNum = newStuNum;
	strcpy(toChangeNode->name, name);
	strcpy(toChangeNode->gender, gender);
	toChangeNode->age = age;
	strcpy(toChangeNode->applyMajor, applyMajor);
}

// 统计功能
void LinkedList::CountContent(const char* countType, const char* content)
{
	int num = 0;
	if (strcmp(countType, "gender") == 0)
	{
		Node* temp = head;
		while (temp != nullptr)
		{
			if (strcmp(temp->gender, content) == 0)
			{
				num++;
			}
			temp = temp->next;
		}
	}
	else if (strcmp(countType, "age") == 0)
	{
		int intContent = atoi(content);
		Node* temp = head;
		while (temp != nullptr)
		{
			if (temp->age == intContent)
			{
				num++;
			}
			temp = temp->next;
		}
	}
	else
	{
		Node* temp = head;
		while (temp != nullptr)
		{
			if (strcmp(temp->applyMajor, content) == 0)
			{
				num++;
			}
			temp = temp->next;
		}
	}
	cout << "所统计的类别 " << countType << " 有" << num << "名同学" << endl;
}

void FunctionInsert(LinkedList& dataList)
{
	int pos;
	int stuNum, age;
	char name[100], gender[10], applyMajor[100];

	cout << "请输入你要插入的考生的位置：（该位置为插入后新内容的期望位置）" << endl;;
	while(1)
	{
		cin >> pos;
		int length = dataList.CountNodes();
		if (pos<1 || pos>length + 1)
		{
			cout << "插入位置无效，请重新输入" << endl;
		}
		else
		{
			break;
		}
	}
	cout << "请依次输入要插入的考生的考号，姓名，性别，年龄及报考类别" << endl;
	cin.ignore();  // 清除输入缓冲区中多余的换行符

	char dataLine[500];
	// 循环确保用户输入有效数据
	while (true)
	{
		cin.getline(dataLine, 500);  // 获取整行输入

		// 检查是否输入了有效内容
		if (dataLine[0] == '\0')  // 输入为空（用户直接按下回车）
		{
			cout << "输入不能为空，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
			continue;  // 重新输入
		}

		istringstream iss(dataLine);
		if (iss >> stuNum >> name >> gender >> age >> applyMajor)
		{
			// 如果输入流解析成功，说明输入是有效的
			dataList.Insert(stuNum, name, gender, age, applyMajor, pos);
			break;  // 跳出循环，继续程序
		}
		else
		{
			// 如果输入流解析失败，说明输入格式有误
			cout << "输入格式错误，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
		}
	}
}

void FunctionDelete(LinkedList& dataList)
{
	int stuNum;
	cout << "请输入要删除的考生的考号：" << endl;
	while(1)
	{
		cin >> stuNum;

		if (!dataList.Found(stuNum))
		{
			cout << "未查询到该考号" << endl;
			return;
		}
		else
		{
			break;
		}
	}
	cout << "你删除的考生信息是：";
	dataList.PrintList(dataList.Found(stuNum));
	dataList.Delete(stuNum);

}

void FunctionFound(LinkedList& dataList)
{
	int stuNum;
	cout << "请输入要查找的考生的考号：" << endl;
	while (1)
	{
		cin >> stuNum;

		if (!dataList.Found(stuNum))
		{
			cout << "未查询到该考号" << endl;
			return;
		}
		else
		{
			break;
		}
	}
	cout << "你查找的考生信息是：";
	dataList.PrintList(dataList.Found(stuNum));
}

void FunctionUpdate(LinkedList& dataList)
{
	int stuNum;
	cout << "请输入要修改的考生的考号：" << endl;
	cin.ignore();
	while (1)
	{
		cin >> stuNum;
		if (!dataList.Found(stuNum))
		{
			cout << "未查询到该考号" << endl;
			return;
		}
		else
		{
			break;
		}
	}

	int newStuNum, age;
	char name[100], gender[10], applyMajor[100];
	cout << "请输入新的考号，姓名，性别，年龄及报考类别" << endl;
	cin.ignore();  // 清除输入缓冲区中多余的换行符

	char dataLine[500];
	// 循环确保用户输入有效数据
	while (true)
	{
		cin.getline(dataLine, 500);  // 获取整行输入

		// 检查是否输入了有效内容
		if (dataLine[0] == '\0')  // 输入为空（用户直接按下回车）
		{
			cout << "输入不能为空，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
			continue;  // 重新输入
		}

		istringstream iss(dataLine);
		if (iss >> newStuNum >> name >> gender >> age >> applyMajor)
		{
			// 如果输入流解析成功，说明输入是有效的
			dataList.UpdateNode(stuNum, newStuNum, name, gender, age, applyMajor);
			break;  // 跳出循环，继续程序
		}
		else
		{
			// 如果输入流解析失败，说明输入格式有误
			cout << "输入格式错误，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
		}
	}
}

void FunctionCount(LinkedList& dataList)
{
	int option;
	cout << "请选择统计类型：1.统计性别 2.统计年龄 3.统计报考类别" << endl;
	while(1)
	{
		cin >> option;
		if (option == 1 || option == 2 || option == 3)
		{
			break;
		}
		else
		{
			cout << "无效选项，请重新输入" << endl;
		}
	}
	char content[100];
	if (option == 1)
	{
		cout << "请输入性别：" << endl;
	}
	else if (option == 2)
	{
		cout << "请输入年龄：" << endl;
	}
	else
	{
		cout << "请输入报考类别：" << endl;
	}
	cin.ignore();
	cin.getline(content, 100);
	dataList.CountContent(option == 1 ? "gender" : (option == 2 ? "age" : "major"), content);
}

int main()
{
	LinkedList dataList;
	int num = 0;
	int stuNum, age;
	char name[100], gender[10], applyMajor[100];

	cout << "首先请建立考生信息系统！" << endl;
	cout << "请输入考生人数：";
	while(true)
	{
		cin >> num;

		// 如果输入失败或输入的数字小于0
		if (cin.fail() || num < 0) 
		{
			// 清除错误状态
			cin.clear();
			// 忽略掉输入流中的无效字符（包括换行符）
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "输入有误，请重新输入" << endl;
		}
		else
		{
			// 如果输入有效且大于等于0，退出循环
			break;
		}
	}


	if(num>0)
	{
		cout << "请依次输入考生的考号，姓名，性别，年龄及报考类别";
		cout << "（提示：性别请直接用男/女表示）" << endl;
	}

	cin.ignore();  // 清除输入缓冲区中多余的换行符（注意！仅在for循环外执行一次）
	for (int i = 0; i < num; i++)
	{

		char dataLine[500];
		// 循环确保用户输入有效数据
		while (true)
		{
			cin.getline(dataLine, 500);  // 获取整行输入

			// 检查是否输入了有效内容
			if (dataLine[0] == '\0')  // 输入为空（用户直接按下回车）
			{
				cout << "输入不能为空，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
				continue;  // 重新输入
			}

			istringstream iss(dataLine);
			if (iss >> stuNum >> name >> gender >> age >> applyMajor)
			{
				// 如果输入流解析成功，说明输入是有效的
				dataList.Insert(stuNum, name, gender, age, applyMajor);
				break;  // 跳出循环，继续程序
			}
			else
			{
				// 如果输入流解析失败，说明输入格式有误
				cout << "输入格式错误，请重新输入考生的考号，姓名，性别，年龄及报考类别" << endl;
			}
		}
	}

	dataList.PrintList(); 

	while(1)
	{
		cout << "请选择您要进行的操作（1为插入，2为删除，3为查找，4为修改，5为统计，0为取消操作）" << endl;
		cout << "操作：";
		int choice;
		while (1)
		{
			cin >> choice;
			if (choice >= 0 && choice <= 5)
			{
				break;
			}
			cout << endl << "操作错误，请重新输入" << endl;
		}

		switch (choice)
		{
		case 0:
			return 0;
			break;
		case 1:
			FunctionInsert(dataList);
			break;
		case 2:
			FunctionDelete(dataList);
			break;
		case 3:
			FunctionFound(dataList);
			break;
		case 4:
			FunctionUpdate(dataList);
			break;
		case 5:
			FunctionCount(dataList);
			break;
		}
		dataList.PrintList();
	}

	return 0;
}
