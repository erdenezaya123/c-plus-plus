#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    int x, y;
};

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int n, m;
    fin >> n >> m;
    vector<Point> points(n);
    vector<int> xs, ys;
    for (int i = 0; i < n; i++) {
        fin >> points[i].x >> points[i].y;
        xs.push_back(points[i].x);
        ys.push_back(points[i].y);
    }

    // 离散化x坐标和y坐标
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    int size_x = xs.size();
    int size_y = ys.size();

    // 创建网格，大小多开一圈以便前缀和从1开始索引
    vector<vector<int>> grid(size_x + 1, vector<int>(size_y + 1, 0));
    for (int i = 0; i < n; i++) {
        int x_index = lower_bound(xs.begin(), xs.end(), points[i].x) - xs.begin() + 1;
        int y_index = lower_bound(ys.begin(), ys.end(), points[i].y) - ys.begin() + 1;
        grid[x_index][y_index] += 1;
    }

    // 计算二维前缀和
    vector<vector<int>> s(size_x + 1, vector<int>(size_y + 1, 0));
    for (int i = 1; i <= size_x; i++) {
        for (int j = 1; j <= size_y; j++) {
            s[i][j] = s[i-1][j] + s[i][j-1] - s[i-1][j-1] + grid[i][j];
        }
    }

    // 处理每个查询
    for (int i = 0; i < m; i++) {
        int k1, k2;
        fin >> k1 >> k2;
        Point p1 = points[k1];
        Point p2 = points[k2];

        // 确定矩形的边界
        int x1 = min(p1.x, p2.x);
        int x2 = max(p1.x, p2.x);
        int y1 = min(p1.y, p2.y);
        int y2 = max(p1.y, p2.y);

        // 找到离散化坐标中对应的索引范围
        int low_x = lower_bound(xs.begin(), xs.end(), x1) - xs.begin();
        int high_x = upper_bound(xs.begin(), xs.end(), x2) - xs.begin() - 1;
        int low_y = lower_bound(ys.begin(), ys.end(), y1) - ys.begin();
        int high_y = upper_bound(ys.begin(), ys.end(), y2) - ys.begin() - 1;

        // 如果矩形内没有点，输出0
        if (low_x > high_x || low_y > high_y) {
            fout << 0 << endl;
            continue;
        }

        // 映射到前缀和索引（从1开始）
        int i1 = low_x + 1;
        int i2 = high_x + 1;
        int j1 = low_y + 1;
        int j2 = high_y + 1;

        // 计算矩形内的点数量
        int count = s[i2][j2] - s[i1-1][j2] - s[i2][j1-1] + s[i1-1][j1-1];
        fout << count << endl;
    }

    fin.close();
    fout.close();
    return 0;
}