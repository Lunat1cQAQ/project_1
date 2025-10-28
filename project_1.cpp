#include <iostream>
#include <string>
#include <stack>
#include <map>
#include <cmath>
#include <vector>
#include <stdexcept>
#include <utility>
using namespace std;

map<string, int> priority = { {"+",1}, {"-",1}, {"*",2}, {"/",2}, {"^",3}, {"n",4} };
map<string, double> constants = { {"pi",3.14159}, {"e",2.71828} };

double calculate(double a, double b, string op) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") return b != 0 ? a / b : throw runtime_error("除零错误");
    if (op == "^") return pow(a, b);
    throw runtime_error("未知运算符");
}

double calculateFunc(string func, double x) {
    if (func == "sin") return sin(x);
    if (func == "cos") return cos(x);
    if (func == "sqrt") return sqrt(x);
    if (func == "log") return log10(x);
    throw runtime_error("未知函数");
}

vector<string> tokenize(string expr) {
    vector<string> tokens;
    string token;

    for (char c : expr) {
        if (isspace(c)) {
            if (!token.empty()) tokens.push_back(token);
            token.clear();
        }
        else if (isalnum(c) || c == '.') {
            token += c;
        }
        else {
            if (!token.empty()) tokens.push_back(token);
            tokens.push_back(string(1, c));
            token.clear();
        }
    }
    if (!token.empty()) tokens.push_back(token);
    return tokens;
}

pair<double, vector<string>> method1(string expr) {
    cout << "\n=== 方法1：转换为后缀表达式求值 ===" << endl;

    vector<string> tokens = tokenize(expr);
    vector<string> postfix;
    stack<string> ops;

    for (int i = 0; i < tokens.size(); i++) {
        string token = tokens[i];

        if (isdigit(token[0])) {
            postfix.push_back(token);
        }
        else if (token == "(") {
            ops.push(token);
        }
        else if (token == ")") {
            while (!ops.empty() && ops.top() != "(") {
                postfix.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty()) ops.pop();
        }
        else if (token == "-" && (i == 0 || tokens[i - 1] == "(")) {
            ops.push("n");
        }
        else if (priority.count(token)) {
            while (!ops.empty() && priority[ops.top()] >= priority[token]) {
                postfix.push_back(ops.top());
                ops.pop();
            }
            ops.push(token);
        }
        else {
            ops.push(token);
        }
    }

    while (!ops.empty()) {
        postfix.push_back(ops.top());
        ops.pop();
    }

    cout << "后缀表达式: ";
    for (string token : postfix) cout << token << " ";
    cout << endl;

    stack<double> nums;
    for (string token : postfix) {
        if (isdigit(token[0])) {
            nums.push(stod(token));
        }
        else if (token == "n") {
            double x = nums.top(); nums.pop();
            nums.push(-x);
        }
        else if (token == "sin" || token == "cos" || token == "sqrt" || token == "log") {
            double x = nums.top(); nums.pop();
            nums.push(calculateFunc(token, x));
        }
        else {
            double b = nums.top(); nums.pop();
            double a = nums.top(); nums.pop();
            nums.push(calculate(a, b, token));
        }
    }

    double result = nums.top();
    cout << "求值结果: " << result << endl;

    return make_pair(result, postfix);
}

// 直接使用方法一的结果，不重新计算
void method2(double result_from_method1) {
    cout << "\n=== 方法2：直接输出结果 ===" << endl;
    cout << "求值结果: " << result_from_method1 << endl;
}

int main() {
    while (true) {
        cout << "\n请输入算术表达式: ";
        string expr;
        getline(cin, expr);

        if (expr == "quit") break;
        if (expr.empty()) continue;

        try {
            for (auto& [name, value] : constants) {
                size_t pos;
                while ((pos = expr.find(name)) != string::npos) {
                    expr.replace(pos, name.length(), to_string(value));
                }
            }

            pair<double, vector<string>> method1_result = method1(expr);
            double result = method1_result.first;
            vector<string> postfix = method1_result.second;

            method2(result);

        }
        catch (exception& e) {
            cout << "错误: " << e.what() << endl;
        }
    }

    return 0;
}