#include <iostream>
#include <iomanip>
using namespace std;

#define SIZE 7

// 树节点
struct Node
{
	int x, y;
	Node* children[4]; // 用来储存子节点（4个方向，所以最多4个）
	int childrenCount;

	Node(int x, int y)
	{
		this->x = x;
		this->y = y;
		for(int i = 0;i<4;i++)
		{
			children[i] = nullptr;
		}
		childrenCount = 0;
	}
};

// 路径
class Path
{
private:
	// 路径坐标
	struct Pair
	{
		int x, y;
		Pair* next;

		Pair(int x, int y): x(x), y(y), next(nullptr) {}
	};
	Pair* head; // 头指针
	Pair* tail; // 尾指针

public:
	Path();
	~Path();

	void Insert(int x, int y);
	void Delete();
	void Print();
};

Path::Path(): head(nullptr), tail(nullptr) {}
Path::~Path()
{
	Pair* current = head;
	while (current)
	{
		Pair* temp = current;
		current = current->next;
		delete temp;
	}
}

// 尾插操作
void Path::Insert(int x, int y)
{
	Pair* newPair = new Pair(x, y);
	if (!head)
	{
		head = newPair;
		tail = newPair;
	}
	else 
	{
		tail->next = newPair;
		tail = tail->next; // 后移尾指针
	}
}

// 删除Path中末尾的Pair
void Path::Delete()
{
	if (!head) // 检查路径是否为空
	{
		return;
	}

	if (head == tail)
	{
		delete head;
		head = tail = nullptr;
		return;
	}

	Pair* current = head;
	while (current->next != tail)
	{
		current = current->next;
	}
	Pair* temp = tail;
	tail = current;
	delete temp;
}

// 打印迷宫路径
void Path::Print()
{
	Pair* current = head;
	bool first = true;

	cout << "Path: ";
	while (current)
	{
		if (!first)
		{
			cout << " --> ";
		}
		first = false;
		cout << "<" << current->x << "," << current->y << ">";
		current = current->next;
	}
	cout << endl;
}

// 判断是否合法
bool IsValid(int x, int y, int maze[SIZE][SIZE], bool visited[SIZE][SIZE])
{
	return x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == 0 && !visited[x][y];
}

Node* BuildTree(int x, int y, int maze[SIZE][SIZE], bool visited[SIZE][SIZE])
{
	Node* node = new Node(x, y);
	visited[x][y] = true;
	int dx[4] = { 0, 1, 0, -1 };
	int dy[4] = { 1, 0, -1, 0 };

	for (int i = 0; i < 4; i++)
	{
		int nx = x + dx[i];
		int ny = y + dy[i];
		if (IsValid(nx, ny,maze, visited))
		{
			Node* child = BuildTree(nx, ny, maze, visited);
			node->children[node->childrenCount] = child;
			node->childrenCount++;
		}
	}
	return node;
}

bool FindPath(Node* node, Path& path)
{
	if (!node)
	{
		return false;
	}

	path.Insert(node->x, node->y);

	if (node->x == SIZE - 2 && node->y == SIZE - 2)
		return true;

	// 遍历子节点（注意：是遍历已填充的子节点）
	for (int i = 0; i < node->childrenCount; i++) 
	{
		if (FindPath(node->children[i], path))
		{
			return true;
		}
	}

	// 回溯
	path.Delete();

	return false;
}

// 释放Node内存（BuildTree中所分配的）
void FreeTree(Node* root)
{
	if (root)
	{
		for (int i = 0; i < root->childrenCount; i++)
		{
			FreeTree(root->children[i]);
		}
		delete root;
	}
}

// 打印迷宫
void PrintMaze(int maze[SIZE][SIZE])
{
	cout << "Maze:" << endl;
	cout << left << "        ";
	for (int i = 0; i < SIZE; i++)
	{
		cout << i << setw(6) << "列";
	}
	cout << endl;
	for (int i = 0; i < SIZE; i++)
	{
		cout << i << setw(7) << "行";
		for (int j = 0; j < SIZE; j++)
		{
			// 起点/终点用S/E表示
			if (i == 1 && j == 1)
			{
				cout << setw(7) << "S";
			}
			else if (i == SIZE - 2 && j == SIZE - 2)
			{
				cout << setw(7) << "E";
			}
			else if (maze[i][j] == 1)
			{
				cout << setw(7) << "#";
			}
			else
			{
				cout << setw(7) << "o";
			}
		}
		cout << endl << endl;
	}
	cout << endl;
}

int main()
{
	int maze[SIZE][SIZE] = {
		{ 1,1,1,1,1,1,1 },
		{ 1,0,1,0,0,0,1 },
		{ 1,0,1,0,1,1,1 },
		{ 1,0,0,0,1,0,1 },
		{ 1,0,1,0,0,0,1 },
		{ 1,0,1,0,1,0,1 },
		{ 1,1,1,1,1,1,1 },
	};
	
	PrintMaze(maze);

	cout << "按下回车键显示迷宫路径";
	cin.get();

	// 生成树
	bool visited[SIZE][SIZE] = { false };
	Node* root = BuildTree(1, 1, maze, visited);
	// 查找路径
	Path path;
	FindPath(root, path);

	path.Print();

	FreeTree(root);
	return 0;
}
