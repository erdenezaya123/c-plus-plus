#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <fstream>

using namespace std;

struct Student {
    string name;
    vector<int> scores;  // 5门课的成绩
    double weighted_score;  // 加权成绩
    
    Student(string n, vector<int> s) : name(n), scores(s) {}
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return 1;
    }

    ifstream input(argv[1]);
    ofstream output(argv[2]);

    if (!input.is_open()) {
        cerr << "Error: Cannot open input file " << argv[1] << endl;
        return 1;
    }

    if (!output.is_open()) {
        cerr << "Error: Cannot open output file " << argv[2] << endl;
        return 1;
    }

    vector<int> credits(5);
    // 读取5门课的学分
    for (int i = 0; i < 5; i++) {
        input >> credits[i];
    }
    
    int n;
    input >> n;
    
    vector<Student> students;
    
    // 读取学生信息
    for (int i = 0; i < n; i++) {
        string name;
        vector<int> scores(5);
        input >> name;
        for (int j = 0; j < 5; j++) {
            input >> scores[j];
        }
        students.push_back(Student(name, scores));
    }
    
    // 计算总学分
    int total_credits = 0;
    for (int credit : credits) {
        total_credits += credit;
    }
    
    // 计算每个学生的加权成绩
    for (auto& student : students) {
        double weighted_score = 0.0;
        for (int i = 0; i < 5; i++) {
            weighted_score += student.scores[i] * (credits[i] * 1.0 / total_credits);
        }
        student.weighted_score = weighted_score;
    }
    
    // 对学生进行排序
    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.weighted_score != b.weighted_score) {
            return a.weighted_score > b.weighted_score;
        }
        
        // 加权成绩相同，按学分从高到低比较单科成绩
        for (int i = 0; i < 5; i++) {
            if (a.scores[i] != b.scores[i]) {
                return a.scores[i] > b.scores[i];
            }
        }
        
        return false;
    });
    
    // 输出结果
    output << fixed << setprecision(2);
    for (const auto& student : students) {
        output << student.name << " " << student.weighted_score << endl;
    }
    
    input.close();
    output.close();
    
    return 0;
}
