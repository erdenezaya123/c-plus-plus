#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// 基类 Sport
class Sport {
protected:
    int minutes, level;
public:
    Sport(int minutes, int level) : minutes(minutes), level(level) {}
    virtual string getDescription() = 0;  // 纯虚函数
    virtual int getSportIntensity() = 0; // 纯虚函数
    virtual ~Sport() {} // 虚析构函数
};

// 子类 SportRun
class SportRun : public Sport {
public:
    SportRun(int m, int l) : Sport(m, l) {}

    string getDescription() override {
        return "You're running for " + to_string(minutes) + " minute(s)";
    }

    int getSportIntensity() override {
        return (minutes / 10) * level; // 整数除法自动取整
    }
};

// 子类 SportBicycle
class SportBicycle : public Sport {
public:
    SportBicycle(int m, int l) : Sport(m, l) {}

    string getDescription() override {
        return "You're riding for " + to_string(minutes) + " minute(s)";
    }

    int getSportIntensity() override {
        int base = minutes / 5; // 整数除法自动取整
        return base * base * level;
    }
};

int main() {
    // 重定向输入输出
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    
    if (!fin.is_open()) {
        cerr << "无法打开input.txt文件" << endl;
        return 1;
    }
    
    if (!fout.is_open()) {
        cerr << "无法创建output.txt文件" << endl;
        return 1;
    }
    
    vector<unique_ptr<Sport>> sports; // 使用智能指针管理内存
    string sportType;
    int minutes, level;
    
    // 从文件读取输入
    while (fin >> sportType >> minutes >> level) {
        if (sportType == "run") {
            sports.push_back(make_unique<SportRun>(minutes, level));
        } else if (sportType == "bike") {
            sports.push_back(make_unique<SportBicycle>(minutes, level));
        }
    }
    
    // 处理每个运动并输出结果
    for (auto& sport : sports) {
        fout << sport->getDescription() << endl;
        fout << "Intensity: " << sport->getSportIntensity() << endl;
        fout << endl; // 空行分隔不同运动
    }
    
    fin.close();
    fout.close();
    
    return 0;
}