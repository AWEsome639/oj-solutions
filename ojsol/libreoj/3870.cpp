// LOJ 3870 「PA 2020」Zabawki
// 操作：翻转任意奇数长度连续子串。
// 长度 3 的翻转交换位置 i 与 i+2（同奇偶），因此同奇偶位置之间可相邻交换；
// 奇长翻转保持元素所在位置的奇偶性（i -> l+r-i，l+r 为偶）。
// 充要条件：两串在奇数位置、偶数位置上的字符多重集合分别相同。
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s, t;
    if (!(cin >> n >> s >> t)) return 0;
    array<array<int,26>,2> cs{}, ct{};
    for (int i = 0; i < n; ++i) {
        cs[i & 1][s[i] - 'a']++;
        ct[i & 1][t[i] - 'a']++;
    }
    cout << (cs == ct ? "TAK" : "NIE") << "\n";
    return 0;
}
