// luogu-P1020 [NOIP 1999 提高组] 导弹拦截
// 第一问：最长不上升子序列长度
// 第二问：覆盖全部导弹所需最少系统数 = 最长严格上升子序列长度（Dilworth）
// 标准头，无 bits/stdc++.h（RULES 第 9 条）
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> a;
    int x;
    while (cin >> x) a.push_back(x);
    int n = (int)a.size();
    if (n == 0) { cout << "0\n0\n"; return 0; }

    // 第一问：最长不上升子序列 = -a 的最长不下降子序列（重复元素可以接）
    vector<int> tails1;
    tails1.reserve(n);
    for (int i = 0; i < n; ++i) {
        int v = -a[i];
        vector<int>::iterator it = upper_bound(tails1.begin(), tails1.end(), v);
        if (it == tails1.end()) tails1.push_back(v);
        else *it = v;
    }

    // 第二问：最长严格上升子序列
    vector<int> tails2;
    tails2.reserve(n);
    for (int i = 0; i < n; ++i) {
        int v = a[i];
        vector<int>::iterator it = lower_bound(tails2.begin(), tails2.end(), v);
        if (it == tails2.end()) tails2.push_back(v);
        else *it = v;
    }

    cout << tails1.size() << "\n";
    cout << tails2.size() << "\n";
    return 0;
}
