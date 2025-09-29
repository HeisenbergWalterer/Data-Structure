#include <iostream>
#include <limits>
#include <cstring>

using namespace std;

const int INF = numeric_limits<int>::max(); // 无限大，用于表示不连通的点

// 边结构体
struct Edge {
    int start, end;
    int cost;
    Edge() : start(-1), end(-1), cost(0) {}
};

// 顶点结构体
struct Vertex {
    char name[20];
    int parent;
    bool visited;
    Vertex() : parent(-1), visited(false) {}
};

// 电网类
class PowerGrid {
public:
    PowerGrid(int n = 0, int m = 0) : numStations(n), numEdges(m), stations(nullptr), edges(nullptr), mst(nullptr) {}

    ~PowerGrid() {
        delete[] stations;
        delete[] edges;
        delete[] mst;
    }

    // 初始化电网顶点
    void initVertices() {
        cout << "请输入顶点的个数：";
        numStations = getValidInput(1, 1024, "顶点个数必须在1到1024之间，请重新输入：");

        stations = new Vertex[numStations];
        cout << "请依次输入各顶点的名称：" << endl;
        for (int i = 0; i < numStations; ++i) {
            cin >> stations[i].name;
        }
    }

    // 初始化电网的边
    void initEdges() {
        cout << "请输入边的数量：";
        numEdges = getValidInput(1, numStations * (numStations - 1) / 2, "边数目错误，请重新输入：");

        edges = new Edge[numEdges];
        cout << "请输入每条边的连接点和权重：" << endl;

        for (int i = 0; i < numEdges; ++i) {
            char start[20], end[20];
            int cost;
            cout << "请输入第 " << i + 1 << " 条边的连接点和权重：";
            cin >> start >> end >> cost;

            int startIdx = findVertexIndex(start);
            int endIdx = findVertexIndex(end);

            if (startIdx == -1 || endIdx == -1 || cost <= 0) {
                cout << "输入无效，请重新输入：" << endl;
                i--;
                continue;
            }

            edges[i].start = startIdx;
            edges[i].end = endIdx;
            edges[i].cost = cost;
        }
    }

    // 构造最小生成树，使用Prim算法
    void prim() {
        bool* inMST = new bool[numStations]; // 记录顶点是否已在最小生成树中
        int* minEdgeCost = new int[numStations]; // 记录每个顶点到MST的最小边权
        int* parent = new int[numStations]; // 记录顶点的父节点

        // 初始化
        for (int i = 0; i < numStations; i++) {
            inMST[i] = false;
            minEdgeCost[i] = INF;
            parent[i] = -1;
        }

        minEdgeCost[0] = 0;  // 从顶点0开始
        parent[0] = -1;

        for (int i = 0; i < numStations - 1; i++) {
            int u = findMinKey(minEdgeCost, inMST);  // 找到不在MST中的顶点，且具有最小边权的顶点
            inMST[u] = true;

            for (int v = 0; v < numStations; v++) {
                // 如果v不在MST中，并且u-v是边，且v的边权小于minEdgeCost[v]，更新parent和minEdgeCost
                if (!inMST[v] && isEdge(u, v) && getEdgeCost(u, v) < minEdgeCost[v]) {
                    parent[v] = u;
                    minEdgeCost[v] = getEdgeCost(u, v);
                }
            }
        }

        // 将构建的最小生成树存储到mst数组中
        mst = new Edge[numStations - 1];  // 确保mst内存分配正确
        int mstIdx = 0;
        for (int i = 1; i < numStations; i++) {
            int u = parent[i];
            int v = i;
            mst[mstIdx].start = u;
            mst[mstIdx].end = v;
            mst[mstIdx].cost = getEdgeCost(u, v);
            mstIdx++;
        }

        cout << "已生成Prim最小生成树!" << endl;

        delete[] inMST;
        delete[] minEdgeCost;
        delete[] parent;
    }

    // 打印最小生成树
    void printMST() {
        cout << "最小生成树的顶点及边为：" << endl;
        for (int i = 0; i < numStations - 1; i++) {
            cout << stations[mst[i].start].name << " -(" << mst[i].cost << ")-> "
                << stations[mst[i].end].name << endl;
        }
    }

private:
    // 获取用户输入并进行有效性检查
    int getValidInput(int minVal, int maxVal, const char* errorMessage) {
        int input;
        while (true) {
            cin >> input;
            if (cin.fail() || input < minVal || input > maxVal) {
                cin.clear();
                cin.ignore(1024, '\n');
                cout << errorMessage;
            }
            else {
                break;
            }
        }
        return input;
    }

    // 查找顶点的索引
    int findVertexIndex(const char* name) {
        for (int i = 0; i < numStations; i++) {
            if (strcmp(stations[i].name, name) == 0) {
                return i;
            }
        }
        return -1;  // 找不到
    }

    // 判断u和v之间是否有边
    bool isEdge(int u, int v) {
        for (int i = 0; i < numEdges; i++) {
            if ((edges[i].start == u && edges[i].end == v) || (edges[i].start == v && edges[i].end == u)) {
                return true;
            }
        }
        return false;
    }

    // 获取u-v边的权重
    int getEdgeCost(int u, int v) {
        for (int i = 0; i < numEdges; i++) {
            if ((edges[i].start == u && edges[i].end == v) || (edges[i].start == v && edges[i].end == u)) {
                return edges[i].cost;
            }
        }
        return INF;  // 无边
    }

    // 找到具有最小边权的顶点
    int findMinKey(int* minEdgeCost, bool* inMST) {
        int min = INF, minIndex = -1;
        for (int v = 0; v < numStations; v++) {
            if (!inMST[v] && minEdgeCost[v] < min) {
                min = minEdgeCost[v];
                minIndex = v;
            }
        }
        return minIndex;
    }

private:
    int numStations;     // 顶点数
    int numEdges;        // 边数
    Vertex* stations;    // 顶点数组
    Edge* edges;         // 边数组
    Edge* mst;           // 最小生成树的边
};

// 用户输入选择
char getUserChoice()
{
    char choice;
    cout << endl << "请选择操作：";

    while (true) {
        cin >> choice;
        if (cin.fail() || choice < 'A' || choice > 'E') {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "输入无效，请重新选择：";
        }
        else {
            break;
        }
    }
    return choice;
}

int main() {
    PowerGrid grid;


    cout << "**    电网造价模拟系统    **" << endl;
    cout << "============================" << endl;
    cout << "**    A---创建电网顶点    **" << endl;
    cout << "**    B---添加电网的边    **" << endl;
    cout << "**    C---构建最小生成树  **" << endl;
    cout << "**    D---显示最小生成树  **" << endl;
    cout << "**    E---退出    程序    **" << endl;
    cout << "============================" << endl;

    while (true) {
        char choice = getUserChoice();
        switch (choice) {
        case 'A':
            grid.initVertices();
            break;
        case 'B':
            grid.initEdges();
            break;
        case 'C':
            grid.prim();
            break;
        case 'D':
            grid.printMST();
            break;
        case 'E':
            return 0;
        }
    }
}
