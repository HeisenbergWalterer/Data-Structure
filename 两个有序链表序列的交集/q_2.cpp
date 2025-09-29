#include <iostream>

using namespace std;

class LinkedList 
{
private:
	class Node 
	{
	public:
		int value;
		Node* next;
		Node(int value): value(value), next(nullptr){}
	};
	Node* head;
	Node* tail;  // 添加尾指针

public:
	LinkedList(): head(nullptr), tail(nullptr) {}
	~LinkedList();

	LinkedList EvaluateUnite(const LinkedList& other) const;
	void Insert(int value);
	void Print() const;
	bool IsAlreadyExist(Node* node, const LinkedList& other) const;
};

// 析构函数，释放链表所有节点的内存
LinkedList::~LinkedList() 
{
	Node* temp = head;
	while (temp != nullptr)
	{
		Node* needDelete = temp;
		temp = temp->next;
		delete needDelete;
	}
}

bool LinkedList::IsAlreadyExist(Node* node, const LinkedList& S) const
{
	Node* current = S.head;
	while (current)
	{
		if (node->value == current->value)
		{
			return true;
		}
		current = current->next;
	}

	return false;
}

// 计算链表交集
LinkedList LinkedList::EvaluateUnite(const LinkedList& other) const 
{
	LinkedList result;
	for (Node* current = head; current != nullptr; current = current->next) 
	{
		for (Node* otherCurrent = other.head; otherCurrent != nullptr; otherCurrent = otherCurrent->next) 
		{
			if (current->value == otherCurrent->value) 
			{
				// 判断是否已经存在
				if (!LinkedList::IsAlreadyExist(current, result))
				{
					result.Insert(current->value);
				}
				break;
			}
		}
	}
	return result;
}

// 插入节点到链表末尾
void LinkedList::Insert(int value) 
{
	Node* newNode = new Node(value);
	if (!head) 
	{
		head = tail = newNode;  // 首次插入时，头指针和尾指针都指向新节点
	}
	else 
	{
		tail->next = newNode;
		tail = newNode;  // 更新尾指针
	}
}

// 打印链表内容
void LinkedList::Print() const 
{
	Node* temp = head;

	if (temp == nullptr)
	{
		cout << "NULL";
	}
	else
	{
		while (temp != nullptr) 
		{
			cout << temp->value;
			if (temp->next != nullptr)
				cout << " ";
			temp = temp->next;
		}
	}
	cout << endl;
}

// 读取用户输入
void Input(LinkedList& S)
{

	int value = 0;
	while (true)
	{
		if (cin >> value)
		{
			if (value == -1)  // 如果为 -1，则结束读取操作
			{
				return;
			}
			if (value <= 0)
			{
				cout << "所输入的序列内容存在除 -1 以外的非正整数，请重新输入" << endl;
				cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 忽略到下一行
			}
			else
			{
				S.Insert(value); // 插入到链表
			}
		}
		else
		{
			// 输入无效，清空错误状态并提示
			cin.clear();  // 清除错误状态
			cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 忽略到下一行
			cout << "所输入的序列内容存在无效输入，请重新输入" << endl;
		}
	}
}

int main() 
{
	LinkedList S1, S2;
	int value;

	cout << "请输入序列S1内容（内容为若干个用空格分隔的正整数，最后以-1结束）" << endl;
	Input(S1);
	cout << "请输入序列S2内容（内容为若干个用空格分隔的正整数，最后以-1结束）" << endl;
	Input(S2);

	LinkedList result = S1.EvaluateUnite(S2);
	cout << "S1与S2交集为：" << endl;
	result.Print();

	return 0;
}