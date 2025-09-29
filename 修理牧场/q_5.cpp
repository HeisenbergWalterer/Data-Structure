#include <iostream>
using namespace std;

// 最小堆
class MinHeap
{
private:
	int* heap;    // 存放数据的堆
	int capacity; // 容量
	int size;     // 实时大小

	// 计算父、子节点
	int LeftChild(int i)
	{
		return i * 2 + 1;
	}
	int RightChild(int i)
	{
		return i * 2 + 2;
	}
	int Parent(int i)
	{
		return (i - 1) / 2;
	}
	// 堆化（保证实现最小堆）
	void Heapify(int i);

public:
	// 构造函数、析构函数
	MinHeap(int capacity)
	{
		this->capacity = capacity;
		heap = new int[capacity];
		size = 0;
	}
	~MinHeap()
	{
		delete[] heap;
	}

	void Insert(int value);
	int ExtractMin();
	int GetSize();
};

void MinHeap::Heapify(int i)
{
	int smallest = i; // 假设目前最小节点为i
	int left = LeftChild(i);
	int right = RightChild(i);

	if (left < size && heap[left] < heap[smallest])
	{
		smallest = left;
	}
	if (right < size && heap[right] < heap[smallest])
	{
		smallest = right;
	}
	if (smallest != i)
	{
		int temp = heap[i];
		heap[i] = heap[smallest];
		heap[smallest] = temp;
		// 从子节点向下递归
		Heapify(smallest);
	}
}

// 先堆底插入元素
void MinHeap::Insert(int value)
{
	if (size == capacity)
	{
		cout << "堆已满，无法再填入数据" << endl;
		return;
	}

	heap[size++] = value;
	
	// 调整堆（原本已是最小堆，所以只需要与父节点比较以决定是否上浮即可）
	int i = size - 1;
	while (i != 0 && heap[Parent(i)] > heap[i])
	{
		int temp = heap[i];
		heap[i] = heap[Parent(i)];
		heap[Parent(i)] = temp;
		i = Parent(i);
	}
}

// 取堆顶元素（即最小元素）
int MinHeap::ExtractMin()
{
	if (size == 0)
	{
		cout << "堆已空，无法再返回堆顶数据" << endl;
		return -1;
	}
	if (size == 1)
	{
		size--;
		return heap[0];
	}

	// 将堆底元素与heap[0]交换，填补了堆顶的空位，通过size--也相当于将原来堆底的位置腾空
	int top = heap[0];
	heap[0] = heap[size - 1];
	size--;
	// 堆化以保持MinHeap
	Heapify(0);

	return top;
}

int MinHeap::GetSize()
{
	return size;
}

// 计算功能
int CalculateCost(MinHeap& minHeap)
{
	int totalCost = 0;
	while (minHeap.GetSize() > 1)
	{
		int cost = 0;
		int first = minHeap.ExtractMin();
		int second = minHeap.ExtractMin();
		cost = first + second;

		// 将“新长度”再次存入最小堆
		minHeap.Insert(cost);
		totalCost += cost;
	}

	return totalCost;
}

int main()
{
	int N;
	cout << "请输入正整数N（N<=10000），表示要将木头锯成N块：" << endl;
	while (true)
	{
		cin >> N;
		if (N < 0 || N>10000)
		{
			cout << "输入的N值有误，请重新输入。" << endl;
		}
		else
		{
			break;
		}
	}

	MinHeap minHeap(N);

	int value;
	cout << "请输入N个正整数，表示每块木头的长度：" << endl;
	for (int i = 0; i < N; i++)
	{
		cin >> value;
		if (value <= 0)
		{
			cout << "输入的数据必须为正整数！" << endl;
			return -1;
		}
		minHeap.Insert(value);
	}

	int cost = CalculateCost(minHeap);
	cout << cost << endl;

	return 0;
}


