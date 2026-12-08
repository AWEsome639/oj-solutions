// LibreOJ #2619 「JSOI2008」球形空间产生器
// 算法：n+1 个球面点到球心等距，两两相减消去 |x|^2 与 R^2，得到 n 元线性方程组，
//       列主元高斯消元求解。时间 O(n^3)，空间 O(n^2)。
//
// 推导：设球心 x=(x_1..x_n)，半径 R，球面点 p_0..p_n。
//   |p_i - x|^2 = R^2
//   => |p_i|^2 - 2 p_i·x + |x|^2 = R^2
//   取 i=0 与 i=1..n 相减，公共项 |x|^2、R^2 同时消去：
//   2 (p_i - p_0)·x = |p_i|^2 - |p_0|^2        (i=1..n)
// 这是关于 x 的 n×n 线性方程组；数据保证球心唯一，故系数矩阵可逆。
// 不需要半径、不需要开方，减法消掉的是 |x|^2 + R^2 这个公共项。
//
// 精度：内部 long double；输出 3 位小数（printf "%.3f"）。
// 负零：仅当 |x_i| < 1e-9（本身四舍五入即 0.000）时把符号置正，避免 "-0.000"；
//       对任何 |x_i| >= 1e-9 的值输出文本不变，不做任何数值截断/夹逼。

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<vector<long double>> p(n + 1, vector<long double>(n));
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j < n; ++j) {
            double v;
            if (scanf("%lf", &v) != 1) return 0;
            p[i][j] = (long double)v;
        }

    // 增广矩阵 A：n 行，前 n 列为系数，最后一列为右端
    vector<vector<long double>> a(n, vector<long double>(n + 1, 0.0L));
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < n; ++j)
            a[i - 1][j] = 2.0L * (p[i][j] - p[0][j]);
        long double rhs = 0.0L;
        for (int j = 0; j < n; ++j)
            rhs += p[i][j] * p[i][j] - p[0][j] * p[0][j];
        a[i - 1][n] = rhs;
    }

    // 列主元高斯消元
    for (int col = 0; col < n; ++col) {
        int piv = col;
        for (int r = col + 1; r < n; ++r)
            if (fabsl(a[r][col]) > fabsl(a[piv][col])) piv = r;
        if (piv != col) swap(a[piv], a[col]);

        for (int r = col + 1; r < n; ++r) {
            long double f = a[r][col] / a[col][col];
            if (f == 0.0L) continue;
            for (int c = col; c <= n; ++c) a[r][c] -= f * a[col][c];
        }
    }

    // 回代
    vector<long double> x(n);
    for (int i = n - 1; i >= 0; --i) {
        long double s = a[i][n];
        for (int j = i + 1; j < n; ++j) s -= a[i][j] * x[j];
        x[i] = s / a[i][i];
    }

    for (int i = 0; i < n; ++i) {
        long double v = x[i];
        // 只消除 -0.000 的符号；|v| < 1e-9 时 v 的 3 位小数表示必为 0.000
        if (v < 1e-9L && v > -1e-9L) v = 0.0L;
        printf(i ? " %.3f" : "%.3f", (double)v);
    }
    putchar('\n');
    return 0;
}
