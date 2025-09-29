#include <iostream>
using namespace std;

#define MAX 1000

// 队列
class Queue
{
private:
	int data[MAX];
	// 首索引与尾索引
	int front;
	int rear;

public:
	Queue() : front(0), rear(0) {}

	bool Empty()
	{
		return front == rear;
	}

	// 将元素加入队尾
	void Push(int x)
	{
		if (rear >= MAX)
		{
			cout << "队列已满，无法添加元素！" << endl;
			return;
		}
		data[rear++] = x;
	}

	// 移除队首元素
	int Pop()
	{
		if (Empty())
		{
			cout << "队列为空，无法移除元素！" << endl;
			return -1;
		}
		return data[front++]; // front++相当于忽略了队首元素
	}
};

bool IsExist(int value, int* customers, int size)
{
	for (int i = 0; i < size; i++)
	{
		if (customers[i] == value)
		{
			return true;
		}
	}
	return false;
}

// 主功能函数
void ProcessBankQueue(int N, int* &customers)
{
	Queue queue_A, queue_B;

	// 存入
	for (int i = 0; i < N; i++)
	{
		if (customers[i] % 2 == 1)
		{
			queue_A.Push(customers[i]);
		}
		else
		{
			queue_B.Push(customers[i]);
		}
	}

	// 输出
	bool first = true;
	int index_A = 0, index_B = 0;
	while (!queue_A.Empty() || !queue_B.Empty()) 
	{
		int value;
		// 窗口 B 输出 1 个顾客
		if (index_A == 2 && !queue_B.Empty())
		{
			value = queue_B.Pop();
			index_A = 0; // A窗口状态复位
			index_B++;   // 更新 B窗口状态
		}
		// 窗口 A 输出 2 个顾客
		else if (index_B == 1 && !queue_A.Empty())
		{
			value = queue_A.Pop();
			index_B = 0; // B窗口状态复位
			index_A++;   // 更新 A窗口状态
		}
		// 优先处理窗口 A 顾客
		else if (!queue_A.Empty())
		{
			value = queue_A.Pop();
			index_A++;
		}
		// 处理窗口 B 剩余顾客
		else if (!queue_B.Empty())
		{
			value = queue_B.Pop();
		}
		if (!first)
		{
			cout << " "; // 非首次输出时，先输出空格
		}
		cout << value;
		first = false;
	}

}

int main()
{
	cout << "请输入顾客总数N（N <= 1000）以及N位顾客编号（编号为正整数）：" << endl;
	int N;

	cin >> N;
	if (cin.fail() || N < 0 || N > 1000)
	{
		cout << "所输入N值有误！" << endl;
		return -1;
	}

	int* customers = new int[N];
	for (int i = 0; i < N; i++)
	{
		cin >> customers[i];
		if (customers[i] < 0 || cin.fail())
		{
			cout << "所输入的顾客编号有误！" << endl;
			delete[] customers; // 释放内存
			return -1;
		}
		else if (IsExist(customers[i], customers, i))
		{
			cout << "所输入的顾客编号存在重复！" << endl;
			delete[] customers; // 释放内存
			return -1;
		}
	}

	ProcessBankQueue(N, customers);
	delete[] customers;

	return 0;
}

