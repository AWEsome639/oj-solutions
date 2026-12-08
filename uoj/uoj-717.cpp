// UOJ #717 扑克比大小 —— 朴素版（真值器/小数据）
// 模型：Z 手牌打成循环序列 Z^∞ 与 A^∞ 比较，首个不同处小者胜，全程相同为平（不算赢）
// 等价判据：Z 赢 <=> ZA < AZ（字典序，等长 |Z|+|A|）
// 统计对象：a 的所有不同子串 Z（按字符串内容去重）
#include <bits/stdc++.h>
using namespace std;
static string a;
static int n;

// Z 是否赢 A
static bool winZ(const string &Z, const string &A) {
    int z = Z.size(), m = A.size();
    for (int i = 0; i < z + m; i++) {
        char c1 = Z[i % z], c2 = A[i % m];
        if (c1 != c2) return c1 < c2;
    }
    return false; // 平局不算赢
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> a)) return 0;
    n = a.size();
    int q; long long type;
    if (!(cin >> q >> type)) return 0;
    // 预处理所有不同子串
    unordered_set<string> seen;
    vector<string> subs;
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            string s = a.substr(i, j - i + 1);
            if (seen.insert(s).second) subs.push_back(s);
        }
    while (q--) {
        int l, r;
        cin >> l >> r;
        string A = a.substr(l - 1, r - l + 1);
        long long cnt = 0;
        for (auto &Z : subs) if (winZ(Z, A)) cnt++;
        cout << cnt << "\n";
    }
    return 0;
}
