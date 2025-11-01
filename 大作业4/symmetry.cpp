#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// 去除字符串两端的空格
string trim(const string& str) {
    size_t start = str.find_first_not_of(" ");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" ");
    return str.substr(start, end - start + 1);
}

// 检查Y轴对称（垂直对称）
bool checkYSymmetry(const vector<string>& pattern) {
    if (pattern.empty()) return true;
    
    int n = pattern.size();
    for (int i = 0; i < n; i++) {
        string line = pattern[i];
        int len = line.length();
        for (int j = 0; j < len / 2; j++) {
            if (line[j] != line[len - 1 - j]) {
                return false;
            }
        }
    }
    return true;
}

// 检查X轴对称（水平对称）
bool checkXSymmetry(const vector<string>& pattern) {
    if (pattern.empty()) return true;
    
    int n = pattern.size();
    for (int i = 0; i < n / 2; i++) {
        if (pattern[i] != pattern[n - 1 - i]) {
            return false;
        }
    }
    return true;
}

// 检查中心对称
bool checkCenterSymmetry(const vector<string>& pattern) {
    if (pattern.empty()) return true;
    
    int n = pattern.size();
    for (int i = 0; i < n; i++) {
        string line = pattern[i];
        int len = line.length();
        for (int j = 0; j < len; j++) {
            if (line[j] != pattern[n - 1 - i][len - 1 - j]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    ifstream input("input.txt");
    ofstream output("output.txt");
    
    int n;
    input >> n;
    input.ignore(); // 忽略换行符
    
    vector<string> lines;
    vector<string> pattern;
    
    // 读取所有行
    for (int i = 0; i < n; i++) {
        string line;
        getline(input, line);
        lines.push_back(line);
    }
    
    // 提取非空行并去除每行两端的空格
    for (const string& line : lines) {
        string trimmed = trim(line);
        if (!trimmed.empty()) {
            pattern.push_back(trimmed);
        }
    }
    
    // 如果图案为空，得分为0
    if (pattern.empty()) {
        output << 0 << endl;
        return 0;
    }
    
    int score = 0;
    
    // 检查各种对称性
    if (checkYSymmetry(pattern)) {
        score += 1;
    }
    if (checkXSymmetry(pattern)) {
        score += 2;
    }
    if (checkCenterSymmetry(pattern)) {
        score += 3;
    }
    
    output << score << endl;
    
    return 0;
}