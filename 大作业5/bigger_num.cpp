#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
using namespace std;

class MyInteger {
private:
    string num; // 存储大整数的字符串

    // 辅助函数：移除前导零
    string removeLeadingZeros(const string& str) {
        int i = 0;
        while (i < str.length() && str[i] == '0') {
            i++;
        }
        // 如果全是零，则返回"0"
        if (i == str.length()) {
            return "0";
        }
        return str.substr(i);
    }

public:
    // 默认构造函数，初始化为0
    MyInteger() : num("0") {}

    // 从字符串构造大整数
    MyInteger(string numStr) {
        num = removeLeadingZeros(numStr);
    }

    // 从整型构造大整数
    MyInteger(int numInt) {
        if (numInt == 0) {
            num = "0";
        } else {
            num = "";
            while (numInt > 0) {
                num = char((numInt % 10) + '0') + num;
                numInt /= 10;
            }
        }
    }

    // 析构函数
    ~MyInteger() {}

    // 返回表示大整数的字符串
    string getnum() {
        return num;
    }

    // 大整数加法
    MyInteger operator+(const MyInteger& bint2) {
        string num1 = this->num;
        string num2 = bint2.num;
        
        // 结果字符串
        string result = "";
        
        // 计算长度
        int len1 = num1.length();
        int len2 = num2.length();
        
        // 从最后一位开始计算
        int carry = 0;
        int i = len1 - 1;
        int j = len2 - 1;
        
        while (i >= 0 || j >= 0 || carry > 0) {
            int digitSum = carry;
            
            if (i >= 0) {
                digitSum += (num1[i] - '0');
                i--;
            }
            
            if (j >= 0) {
                digitSum += (num2[j] - '0');
                j--;
            }
            
            result = char((digitSum % 10) + '0') + result;
            carry = digitSum / 10;
        }
        
        MyInteger res(result);
        return res;
    }

    // 大整数减法（保证结果非负）
    MyInteger operator-(const MyInteger& bint2) {
        string num1 = this->num;
        string num2 = bint2.num;
        
        // 结果字符串
        string result = "";
        
        // 计算长度
        int len1 = num1.length();
        int len2 = num2.length();
        
        // 从最后一位开始计算
        int borrow = 0;
        int i = len1 - 1;
        int j = len2 - 1;
        
        while (i >= 0) {
            int digit1 = (num1[i] - '0') - borrow;
            int digit2 = (j >= 0) ? (num2[j] - '0') : 0;
            
            if (digit1 < digit2) {
                digit1 += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            
            result = char((digit1 - digit2) + '0') + result;
            i--;
            j--;
        }
        
        MyInteger res(result);
        return res;
    }

    // 大整数乘法
    MyInteger operator*(const MyInteger& bint2) {
        string num1 = this->num;
        string num2 = bint2.num;
        
        int len1 = num1.length();
        int len2 = num2.length();
        
        if (len1 == 0 || len2 == 0 || num1 == "0" || num2 == "0") {
            return MyInteger(string("0"));
        }
        
        // 将结果初始化为0
        string result(len1 + len2, '0');
        
        // 执行乘法运算
        for (int i = len1 - 1; i >= 0; i--) {
            for (int j = len2 - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                
                int p1 = i + j;
                int p2 = i + j + 1;
                int sum = mul + (result[p2] - '0');
                
                result[p2] = char(sum % 10 + '0');
                result[p1] = char((result[p1] - '0') + sum / 10 + '0');
            }
        }
        
        // 移除前导零
        MyInteger res(result);
        return res;
    }
};

// 测试代码
int main() {
    // 打开输入和输出文件
    ifstream inputFile("input.txt");
    ofstream outputFile("output.txt");
    
    if (!inputFile.is_open()) {
        outputFile << "Error: Could not open input.txt" << endl;
        outputFile.close();
        return 1;
    }
    
    if (!outputFile.is_open()) {
        inputFile.close();
        cout << "Error: Could not open output.txt" << endl;
        return 1;
    }
    
    string operation;
    while (inputFile >> operation) {
        if (operation == "ADD") {
            string num1, num2;
            inputFile >> num1 >> num2;
            MyInteger a(num1);
            MyInteger b(num2);
            MyInteger result = a + b;
            outputFile << "Addition (" << num1 << " + " << num2 << "): " << result.getnum() << endl;
        } 
        else if (operation == "SUB") {
            string num1, num2;
            inputFile >> num1 >> num2;
            MyInteger a(num1);
            MyInteger b(num2);
            MyInteger result = a - b;
            outputFile << "Subtraction (" << num1 << " - " << num2 << "): " << result.getnum() << endl;
        } 
        else if (operation == "MUL") {
            string num1, num2;
            inputFile >> num1 >> num2;
            MyInteger a(num1);
            MyInteger b(num2);
            MyInteger result = a * b;
            outputFile << "Multiplication (" << num1 << " * " << num2 << "): " << result.getnum() << endl;
        }
        else {
            outputFile << "Unknown operation: " << operation << endl;
        }
    }
    
    // 关闭文件
    inputFile.close();
    outputFile.close();
    
    return 0;
}
