#include <bits/stdc++.h>
using namespace std;

int main() {
    // 读取输入的 6 个双精度浮点数
    double x1, y1, x2, y2, x3, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

    // 使用三角形面积公式计算面积
    double area = abs((x1 * y2 + x2 * y3 + x3 * y1) - (y1 * x2 + y2 * x3 + y3 * x1)) / 2.0;

    // 输出结果，保留两位小数
    cout << fixed << setprecision(2) << area << endl;

    return 0;
}
