#include <iostream>
#include <iomanip>
#include <random>
#include <ctime>
using namespace std;

const int MAX_INT = 2147483647; // 最大整数
const int RADIX_BUCKETS = 10;   // 基数排序桶数
const int SIZE = 100000;  // 随机数最大个数

// 排序算法选择菜单
void Menu()
{
	cout << "**              排序算法比较              **" << endl
		<< "============================================" << endl
		<< "**              1 --- 冒泡排序            **" << endl
		<< "**              2 --- 选择排序            **" << endl
		<< "**              3 --- 直接插入排序        **" << endl
		<< "**              4 --- 希尔排序            **" << endl
		<< "**              5 --- 快速排序            **" << endl
		<< "**              6 --- 堆排序              **" << endl
		<< "**              7 --- 归并排序            **" << endl
		<< "**              8 --- 基数排序            **" << endl
		<< "**              9 --- 退出程序排序        **" << endl
		<< "============================================" << endl;
}

// 生成随机数
void GenerateRandomNum(int n, int*& data)
{
	// 在内部进行的内存分配，所以要注意通过对data指针的引用传出
	data = new int[n];
	random_device rd;  // 获取一个随机的种子
	mt19937 gen(rd()); // 初始化Mersenne Twister引擎
	uniform_int_distribution<> dis(0, MAX_INT);

	for (int i = 0; i < n; i++)
	{
		data[i] = dis(gen);
	}
}

// 冒泡排序：O(n?)，适用于小数据集。 
// 基本思路：通过不断交换相邻元素的方式，将大的元素逐渐移动到数组的右边。
void BubbleSort(int n, int* data, long long& count, double& time)
{
	clock_t start = clock(); // 获取当前时间
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - 1 - i; j++)
		{
			if (data[j] > data[j + 1]) // 升序排列
			{
				swap(data[j], data[j + 1]);
				count++;
			}
		}
	}
	clock_t end = clock();  // 获取结束时间
	time = double(end - start) / CLOCKS_PER_SEC;  // 计算程序运行时间（秒）
}

// 选择排序：O(n?)，适用于小数据集。 
// 基本思路：每次选择未排序部分的最小值，与当前元素交换位置。
void SelectSort(int n, int* data, long long& count, double& time)
{
	clock_t start = clock(); 
	for (int i = 0; i < n - 1; i++)
	{
		int minDex = i;
		for (int j = i + 1; j < n; j++)
		{
			if (data[j] < data[minDex])
			{
				minDex = j;
			}
		}
		if (minDex != i)
		{
			swap(data[i], data[minDex]);
			count++;
		}
	}
	clock_t end = clock();
	time = double(end - start) / CLOCKS_PER_SEC;
}

// 直接插入排序：O(n?)，适用于小数据集。
// 基本思路：通过不断将当前元素插入到已排序部分的适当位置来完成排序。
void InsertSort(int n, int* data, long long& count, double& time)
{
	clock_t start = clock();
	for (int i = 1; i < n; i++)
	{
		int temp = data[i]; // 当前需要插入排序的元素
		int j = i - 1; // 已排序部分的最后一个元素（也是已排序部分中的max），即目前需要排列元素的前一个元素
		
		// 插入操作
		while (j >= 0 && data[j] > temp)
		{
			data[j + 1] = data[j]; // 比temp大的话即后移一位（为之后temp的插入空出位置）
			j--;
		}
		if(j!=i-1)
		{
			data[j + 1] = temp;
			count++;
		}
	}
	clock_t end = clock();
	time = double(end - start) / CLOCKS_PER_SEC;
}

// 希尔排序：O(n log n) ~ O(n?)，适用于中等规模的数据集。
// 基本思路：通过分组逐渐减少步长，直到使用插入排序对数据进行排序。
void ShellSort(int n, int* data, long long& count, double& time)
{
	clock_t start = clock();
	
	// 使用经典的 gap 序列（n/2, n/4, ..., 1）
	for (int gap = n / 2; gap > 0; gap /= 2)
	{
		// 对间隔为gap的子数组进行插入排序
		for (int i = gap; i < n; i += gap)
		{
			int temp = data[i];
			int j = i - gap;

			// 插入操作
			while (j >= 0 && data[j] > temp)
			{
				data[j + gap] = data[j];
				j -= gap;
				count++;
			}
			data[j + gap] = temp;
		}
	}
	clock_t end = clock();
	time = double(end - start) / CLOCKS_PER_SEC;
}

// 快速排序：O(n log n)，适用于大数据集。
// 基本思路：通过选择一个基准元素，将数组分成两部分，一部分小于基准，另一部分大于基准，再递归排序两部分。
int Partition(int* data, int start, int end, long long& count)
{
	int pivot = data[end]; // 先将末尾元素作为基准元素
	int i = start - 1; // i表示小于pivot部分的末尾元素索引
	for (int j = start; j < end; j++)
	{
		if (data[j] < pivot)
		{
			i++;
			swap(data[i], data[j]);
			count++;
		}
	}
	swap(data[i + 1], data[end]);
	count++;
	return i + 1;
}

void QuickSort(int* data, int start, int end, long long& count)
{
	// start、end分别表示当前数组的首尾索引
	if (start < end)
	{
		int pi = Partition(data, start, end, count);
		QuickSort(data, start, pi - 1, count);
		QuickSort(data, pi + 1, end, count);
	}
}

// 堆排序：O(n log n)，适用于大数据集。
// 基本思路：通过构建大根堆来选择最大元素，并将其放置到数组的末尾，然后调整堆。
void Heapify(int n, int i, int* data, long long& count) // 堆化（实现最大堆）
{
	int largest = i; // 假设当前节点为最大
	int left = i * 2 + 1;
	int right = i * 2 + 2;

	if (left < n && data[left] > data[largest])
	{
		largest = left;
	}
	if (right < n && data[right] > data[largest])
	{
		largest = right;
	}
	if (largest != i)
	{
		swap(data[largest], data[i]);
		count++;
		Heapify(n, largest, data, count);  // 递归堆化
	}
}

void HeapSort(int n, int* data, long long& count)
{
	// 建立最大堆
	for (int i = n / 2 - 1; i >= 0; i--)
	{
		Heapify(n, i, data, count);
	}
	// 堆排序：逐步将最大元素交换到数组末尾，并缩小堆的范围
	for (int i = n - 1; i > 0; i--)
	{
		swap(data[0], data[i]);
		count++;

		// 调整堆，n=i 容量依次减一，即相当于将原堆顶元素移除
		Heapify(i, 0, data, count);
	}
}

// 归并排序：O(n log n)，适用于大数据集。
// 基本思路：通过分治法，将数组分成两部分分别排序，再合并已排序的两部分。
void Merge(int* data, int start, int mid, int end, long long& count)
{
	int size_1 = mid - start + 1;
	int size_2 = end - mid;
	int* array_1 = new int[size_1];
	int* array_2 = new int[size_2];

	// 将数据从原数组复制到临时数组
	for (int i = 0, j = start; i < size_1; i++, j++)
	{
		array_1[i] = data[j];
	}
	for (int i = 0, j = mid + 1; i < size_2; i++, j++)
	{
		array_2[i] = data[j];
	}

	// 合并两个临时数组
	int i = 0, j = 0, k = start;
	while (i < size_1 && j < size_2)
	{
		if (array_1[i] <= array_2[j])
		{
			data[k] = array_1[i];
			i++;
		}
		else
		{
			data[k] = array_2[j];
			j++;
		}
		k++;
	}

	// 将剩余的元素复制到原数组
	while (i < size_1)
	{
		data[k] = array_1[i];
		count++;
		i++;
		k++;
	}
	while (j < size_2)
	{
		data[k] = array_2[j];
		count++;
		j++;
		k++;
	}

	delete[] array_1;  // 释放内存
	delete[] array_2;  // 释放内存
}

void MergeSort(int* data, int start, int end, long long& count)
{
	if (start < end)
	{
		int mid = start + (end - start) / 2;
		MergeSort(data, start, mid, count);   // 左半部分排序
		MergeSort(data, mid + 1, end, count); // 右半部分排序
		Merge(data, start, mid, end, count);  // 合并两个已排序的部分
	}
}

// 基数排序：O(n * k)，适用于数据范围较小的场景。
// 基本思路：通过将数据按位进行分组处理，逐位排序直到所有位数均已处理。
struct ListNode 
{
	int value;
	ListNode* next;
	ListNode(int v) : value(v), next(nullptr) {}
};

// 用链式队列来实现桶
class LinkedList 
{
private:
	ListNode* first;
	ListNode* last;

public:
	LinkedList() : first(nullptr), last(nullptr) {}

	~LinkedList()
	{
		ListNode* temp = first;
		while (temp && temp == last)
		{
			ListNode* needDelete = temp;
			temp = temp->next;
			delete needDelete;
		}
		if(!first)
		{
			first = nullptr;
		}
	}

	// “尾进”
	void Push(int value)
	{
		ListNode* newNode = new ListNode(value);
		if (!first)
		{
			first = last = newNode;
		}
		else
		{
			last->next = newNode;
			last = last->next;
		}
	}

	// 获取链表的所有元素，并存储到数组中
	void ToArray(int* array, int& index) 
	{
		ListNode* temp = first;
		while (temp) 
		{
			array[index++] = temp->value;
			temp = temp->next;
		}
	}
};

void RadixSort(int n, int* data, long long& count, double& time)
{
	clock_t start = clock();

	// 找出max
	int maxNum = data[0];
	for (int i = 1; i < n; i++)
	{
		if (data[i] > maxNum)
		{
			maxNum = data[i];
		}
	}

	// 用桶的方式实现排序
	LinkedList buckets[RADIX_BUCKETS];  // 每个桶是一个链式队列

	// 基数排序过程
	for (int digit = 1; maxNum / digit > 0; digit *= 10)
	{
		// 注意：在新一轮开始时清空桶
		for (int i = 0; i < RADIX_BUCKETS; i++)
		{
			buckets[i] = LinkedList();  // 重新初始化桶
		}

		// 将元素放入相应的桶中
		for (int i = 0; i < n; i++)
		{
			int d = (data[i] / digit) % 10;  // 提取当前位上的数字
			buckets[d].Push(data[i]);      // 将数据放入桶中
		}
	}

	// 按顺序从桶中放回数组中
	int index = 0;
	for (int d = 0; d < 10; d++)
	{
		buckets[d].ToArray(data, index);  // 将桶中的数据复制回数组
	}

	clock_t end = clock();
	time = double(end - start) / CLOCKS_PER_SEC;
}

// 获取输入
bool GetInput(int& input) 
{
	cout << endl << left << setw(40) << "请选择排序算法：";
	cin >> input;
	if (!(cin) || input < 1 || input > 9) 
	{
		cout << "所输入选项有误，请重新选择" << endl;
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return false;
	}
	return true;
}

void UpdateArray(int n, int* data, int*& numArray)
{
	for (int i = 0; i < n; i++)
	{
		numArray[i] = data[i];
	}
}

int main()
{
	Menu();
	int n;
	const char* str = "";
	cout << "请输入要产生的随机数的个数：";
	cin >> n;
	
	int* data = nullptr;
	GenerateRandomNum(n, data);

	while (true)
	{
		int* numArray = new int[n];
		UpdateArray(n, data, numArray);

		int input;
		// 获取input值
		if (!GetInput(input)) 
		{
			continue;
		}

		long long count = 0;
		double time = 0.0;

		clock_t start_time = 0, end_time = 0;
		if (input == 1)
		{
			BubbleSort(n, numArray, count, time);
			str = "冒泡排序";
		}
		else if (input == 2)
		{
			SelectSort(n, numArray, count, time);
			str = "选择排序";
		}
		else if (input == 3)
		{
			InsertSort(n, numArray, count, time);
			str = "直接插入排序";
		}
		else if (input == 4)
		{
			ShellSort(n, numArray, count, time);
			str = "希尔排序";
		}
		else if (input == 5)
		{
			start_time = clock();
			QuickSort(numArray, 0, n - 1, count);
			end_time = clock();
			time = double(end_time - start_time) / CLOCKS_PER_SEC;
			str = "快速排序";
		}
		else if (input == 6)
		{
			start_time = clock();
			HeapSort(n, numArray, count);
			end_time = clock();
			time = double(end_time - start_time) / CLOCKS_PER_SEC;
			str = "堆排序";
		}
		else if (input == 7)
		{
			start_time = clock();
			MergeSort(numArray, 0, n - 1, count);
			end_time = clock();
			time = double(end_time - start_time) / CLOCKS_PER_SEC;
			str = "归并排序";
		}
		else if (input == 8)
		{
			RadixSort(n, numArray, count, time);
			str = "基数排序";
		}
		else if (input == 9)
		{
			return 0;
		}
		cout << str << setw(40 - strlen(str)) << "所用时间（单位：毫秒）：" << time * 1000 << endl;
		cout << str << setw(40 - strlen(str)) << "交换次数：" << count << endl;

		delete [] numArray;
	}
}