#include <iostream>
#include <string>
#include <unordered_set>
#include <fstream>
using namespace std;

int main() {
    // 从文件读取输入并写入输出
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        int m = s.length();
        
        // 将字符串复制一份接在后面，模拟环
        string double_s = s + s;
        
        unordered_set<string> substring_set;
        
        // 遍历所有可能的起始位置和长度
        for (int start = 0; start < m; start++) {
            for (int len = 1; len <= m; len++) {
                string substring = double_s.substr(start, len);
                substring_set.insert(substring);
            }
        }
        
        cout << substring_set.size() << endl;
    }
    
    return 0;
}