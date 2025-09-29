#include <iostream>
#include <cctype>
#include <cstring>
using namespace std;

// 栈类定义
class Stack
{
private:
    char data[100]; // 存储栈元素
    int top;        // 栈顶指针

public:
    // 构造函数，初始化栈顶指针
    Stack() : top(-1) {}

    void push(char c)
    {
        if (top < 99)
        {
            data[++top] = c;
        }
    }

    char pop()
    {
        return (top >= 0) ? data[top--] : '\0';
    }

    char peek()
    {
        return (top >= 0) ? data[top] : '\0';
    }

    bool isEmpty()
    {
        return top == -1;
    }
};

// 定义运算符优先级
int precedence(char op)
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// 判断字符是否为运算符
bool isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// 验证表达式是否合法
bool validateExpression(char* expression, bool* isMinus)
{
    int balance = 0;
    char previous = '\0';    // 用于记录前一个字符
    char parentheses[100];   // 用于检查括号匹配
    int top = -1;            // 模拟栈的栈顶指针

    bool decimalPointAllowed = true; // 用于检测小数点是否合法
    bool lastWasOperator = true;     // 用于检测正负号是否表示数字的符号

    for (int i = 0; expression[i] != '\0'; ++i)
    {
        char ch = expression[i];

        // 跳过空格
        if (ch == ' ')
        {
            continue;
        }

        // 检查是否包含非法字符（只能是数字、小数点、运算符和括号）
        if (!(isdigit(ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(' || ch == ')' || ch == '.'))
        {
            cout << "表达式存在非法字符输入，请重新输入！" << endl;
            return false;
        }

        // 如果前一个字符是负号并且后面是数字，则标记为负数
        if ((ch == '-' || ch == '+') && isdigit(expression[i + 1]))
        {
            if (ch == '-')
            {
                isMinus[i + 1] = true;  // 标记当前位置为负数
            }
            expression[i] = ' ';

            previous = ch;
            continue;
        }

        // 检查表达式不能以二元运算符开始
        if (previous == '\0' && (ch == '+' || ch == '-' || ch == '*' || ch == '/'))
        {
            cout << "表达式不能以二元运算符开始，请重新输入！" << endl;
            return false;
        }

        // 检查括号前后是否连接正确
        if ((isdigit(ch) && previous == ')') || (ch == '(' && isdigit(previous)))
        {
            cout << "表达式中数字与括号的连接不正确，请重新输入！" << endl;
            return false;
        }

        // 检查括号是否匹配
        if (ch == '(')
        {
            if (top < 99) {
                parentheses[++top] = ch;
                balance++; // 增加括号平衡计数
            }
            else {
                cout << "表达式括号过多，请重新输入！" << endl;
                return false;
            }
        }
        else if (ch == ')')
        {
            if (top == -1)
            {
                cout << "表达式括号不匹配，请重新输入！" << endl;
                return false;
            }
            top--;
            balance--; // 减少括号平衡计数
        }

        // 检查二元运算符的前后连接
        if ((ch == '+' || ch == '-' || ch == '*' || ch == '/') &&
            (!isdigit(previous) && previous != ')' && previous != '.'))
        {
            cout << "表达式中每个二元运算符前后必须连接数字，请重新输入！" << endl;
            return false;
        }

        // 检查小数点是否合法
        if (ch == '.') {
            if (!decimalPointAllowed || !isdigit(previous)) {
                cout << "小数点使用不合法，请重新输入！" << endl;
                return false;
            }
            decimalPointAllowed = false; // 禁止连续小数点
        }
        else if (!isdigit(ch)) {
            decimalPointAllowed = true; // 遇到非数字时恢复小数点使用
        }

        // 更新状态
        lastWasOperator = (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(');
        previous = ch; // 更新前一个字符
    }

    // 检查表达式是否以运算符或小数点结束
    if (previous == '+' || previous == '-' || previous == '*' || previous == '/' || previous == '.') {
        cout << "表达式不能以运算符或小数点结尾，请重新输入！" << endl;
        return false;
    }

    // 检查括号是否匹配
    if (balance != 0)
    {
        cout << "表达式括号不匹配，请重新输入！" << endl;
        return false;
    }

    return true; // 所有检查通过，返回有效
}

// 中缀表达式转后缀表达式
class ExpressionConverter {
private:
    Stack stack;

public:
    void infixToPostfix(const char* infix, const bool* isMinus, char* postfix)
    {
        int j = 0; // 后缀表达式的索引
        bool readingNumber = false; // 用于标识是否正在读取一个多位数字

        for (int i = 0; infix[i] != '\0'; ++i)
        {
            char c = infix[i];

            // 跳过空格
            if (isspace(c))
            {
                continue;
            }

            // 如果是数字或小数点，直接添加到后缀表达式
            if (isdigit(c) || c == '.')
            {
                // 如果是负数，在数字前添加负号
                if (isMinus[i])
                {
                    postfix[j++] = '-';
                }

                // 读取整个数字（多位数字的情况）
                while (isdigit(c) || c == '.')
                {
                    postfix[j++] = c; // 将数字字符添加到后缀表达式
                    c = infix[++i];   // 继续读取下一个字符
                }

                postfix[j++] = ' '; // 数字结束后加空格
                --i; // 回退一格，以便下一个循环继续处理当前字符
            }
            // 如果是左括号，压入栈中
            else if (c == '(')
            {
                stack.push(c);
            }
            // 如果是右括号，将栈中运算符弹出直到遇到左括号
            else if (c == ')')
            {
                while (!stack.isEmpty() && stack.peek() != '(')
                {
                    postfix[j++] = stack.pop();
                    postfix[j++] = ' ';
                }
                stack.pop(); // 弹出左括号
            }
            // 如果是运算符
            else if (isOperator(c))
            {
                // 将栈中优先级高于或等于当前运算符的运算符弹出
                while (!stack.isEmpty() && precedence(stack.peek()) >= precedence(c)) 
                {
                    postfix[j++] = stack.pop();
                    postfix[j++] = ' ';
                }
                stack.push(c);
            }
        }

        // 将栈中剩余的运算符弹出
        while (!stack.isEmpty())
        {
            postfix[j++] = stack.pop();
            postfix[j++] = ' ';
        }

        // 去掉多余的空格
        if (j > 0 && postfix[j - 1] == ' ')
        {
            --j;
        }
        postfix[j] = '\0'; // 添加字符串结束符
    }
};

int main()
{
    char infix[100];
    char postfix[100];
    bool isMinus[100] = { false };

    // 提示用户输入中缀表达式
    cout << "请输入中缀表达式：" << endl;
    cin.getline(infix, 100);

    // 验证表达式是否合法
    if (!validateExpression(infix, isMinus))
    {
        return 1;
    }

    // 创建转换器对象
    ExpressionConverter converter;

    // 转换为后缀表达式
    converter.infixToPostfix(infix, isMinus, postfix);

    // 输出结果
    cout << "后缀表达式为：" << endl << postfix << endl;

    return 0;
}
