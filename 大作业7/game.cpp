#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <stack>
#include <set>
#include <cmath>

using namespace std;

// 计算表达式值（考虑运算符优先级）
int calculate(const string& expr) {
    stack<int> nums;
    stack<char> ops;
    
    for (int i = 0; i < expr.length(); i++) {
        if (isdigit(expr[i])) {
            // 读取完整数字
            int num = 0;
            while (i < expr.length() && isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            i--; // 回退一位
            nums.push(num);
        } else {
            char op = expr[i];
            // 处理运算符优先级
            while (!ops.empty() && ((op == '+' || op == '-') && (ops.top() == '*' || ops.top() == '/')) ){
                char topOp = ops.top();
                ops.pop();
                int b = nums.top(); nums.pop();
                int a = nums.top(); nums.pop();
                
                if (topOp == '*') nums.push(a * b);
                else if (topOp == '/') {
                    if (b == 0) return -9999; // 除零错误
                    nums.push(a / b);
                }
            }
            ops.push(op);
        }
    }
    
    // 处理剩余运算
    while (!ops.empty()) {
        char op = ops.top();
        ops.pop();
        int b = nums.top(); nums.pop();
        int a = nums.top(); nums.pop();
        
        switch (op) {
            case '+': nums.push(a + b); break;
            case '-': nums.push(a - b); break;
            case '*': nums.push(a * b); break;
            case '/': 
                if (b == 0) return -9999;
                nums.push(a / b);
                break;
        }
    }
    
    return nums.top();
}

// 生成所有可能的表达式
void generateExpressions(vector<int>& nums, set<string>& results) {
    sort(nums.begin(), nums.end());
    
    do {
        // 四个运算符位置，每个位置4种可能
        for (int op1 = 0; op1 < 4; op1++) {
            for (int op2 = 0; op2 < 4; op2++) {
                for (int op3 = 0; op3 < 4; op3++) {
                    // 构建表达式字符串
                    string expr;
                    expr += to_string(nums[0]);
                    
                    // 添加运算符
                    char ops[] = {'+', '-', '*', '/'};
                    if (nums.size() > 1) {
                        expr += ops[op1];
                        expr += to_string(nums[1]);
                    }
                    if (nums.size() > 2) {
                        expr += ops[op2];
                        expr += to_string(nums[2]);
                    }
                    if (nums.size() > 3) {
                        expr += ops[op3];
                        expr += to_string(nums[3]);
                    }
                    if (nums.size() > 4) {
                        // 对于5-6张牌的情况，需要更多运算符
                        expr += ops[0]; // 简单处理，实际需要更多循环
                        expr += to_string(nums[4]);
                    }
                    if (nums.size() > 5) {
                        expr += ops[0];
                        expr += to_string(nums[5]);
                    }
                    
                    // 计算表达式值
                    int result = calculate(expr);
                    if (result == 24) {
                        results.insert(expr);
                    }
                }
            }
        }
    } while (next_permutation(nums.begin(), nums.end()));
}

int main() {
    // 文件输入输出
    ifstream infile("input.txt");
    ofstream outfile("output.txt");
    
    int n;
    infile >> n;
    vector<int> nums(n);
    
    for (int i = 0; i < n; i++) {
        infile >> nums[i];
    }
    
    set<string> results;
    generateExpressions(nums, results);
    
    // 输出结果到文件
    for (const string& expr : results) {
        outfile << expr << endl;
    }
    outfile << results.size() << endl;
    
    infile.close();
    outfile.close();
    
    return 0;
}