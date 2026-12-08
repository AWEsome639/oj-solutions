// LOJ 10241 「一本通 6.7 例 1」取石子游戏 1
// N 颗石子，每人取 1..K 颗，取走最后一颗者胜，双方最优。
// 结论：必败态为 N % (K+1) == 0；先手胜输出 1，否则 2。
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, K;
    if (!(cin >> N >> K)) return 0;
    cout << (N % (K + 1) == 0 ? 2 : 1) << '\n';
    return 0;
}
