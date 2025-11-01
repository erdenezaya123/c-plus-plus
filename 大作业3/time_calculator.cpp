#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// 判断是否为闰年
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 获取某个月的天数
int getDaysInMonth(int year, int month) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

// 日期后缀函数
string getDaySuffix(int day) {
    if (day == 1 || day == 21 || day == 31) {
        return "st";
    } else if (day == 2 || day == 22) {
        return "nd";
    } else if (day == 3 || day == 23) {
        return "rd";
    } else {
        return "th";
    }
}

// 月份名称函数
string getMonthName(int month) {
    string months[] = {"", "January", "February", "March", "April", "May", "June", 
                       "July", "August", "September", "October", "November", "December"};
    return months[month];
}

int main() {
    ifstream input("input.txt");
    ofstream output("output.txt");
    
    int n;
    input >> n;
    
    for (int i = 0; i < n; i++) {
        int year, month, day, hour, minute, second, t;
        input >> year >> month >> day >> hour >> minute >> second >> t;
        
        // 将总秒数加到当前时间
        second += t;
        
        // 处理秒进位到分
        minute += second / 60;
        second %= 60;
        
        // 处理分进位到时
        hour += minute / 60;
        minute %= 60;
        
        // 处理时进位到天
        day += hour / 24;
        hour %= 24;
        
        // 处理天数进位，直到天数在合理范围内
        while (day > getDaysInMonth(year, month)) {
            day -= getDaysInMonth(year, month);
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }
        
        // 格式化输出
        string suffix = getDaySuffix(day);
        string monthName = getMonthName(month);
        
        output << monthName << " " << day << suffix << " " 
               << (hour < 10 ? "0" : "") << hour << ":" 
               << (minute < 10 ? "0" : "") << minute << ":" 
               << (second < 10 ? "0" : "") << second << ", " << year << endl;
    }
    
    input.close();
    output.close();
    return 0;
}