// LOJ 6817 「THUPC 2022 初赛」数正方体 —— 顶面/底面行号和差分
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c;
    cin >> r >> c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<string> g(r + 1);
    for (int i = 1; i <= r; ++i) getline(cin, g[i]);

    // 末行：非 '.' 字符个数 = 4m+1，'.' 个数 = 2n
    const string &last = g[r];
    int p = 1; // 1-based 第一个 '.' 位置
    while (p <= c && last[p - 1] != '.') ++p;
    int m = (p - 2) / 4;
    int n = (c - p + 1) / 2;

    // 所有底面所在行号之和 = m*n*(r-n)
    long long ans = 1LL * m * n * (r - n);

    // 每个顶面（/   /）位于第 i 行，从底面行号和中减去
    for (int i = 1; i <= r; ++i) {
        const string &s = g[i];
        for (int j = 0; j + 4 < c; ) {
            if (s[j] == '/' && s[j + 1] == ' ' && s[j + 2] == ' ' &&
                s[j + 3] == ' ' && s[j + 4] == '/') {
                ans -= i;
                j += 4;
            } else {
                ++j;
            }
        }
    }

    cout << ans / 3 << '\n';
    return 0;
}
