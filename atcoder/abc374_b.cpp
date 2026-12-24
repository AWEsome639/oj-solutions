#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!(cin >> S >> T)) return 0;
    int n = (int)S.size(), m = (int)T.size();
    int len = max(n, m);
    for (int i = 0; i < len; ++i) {
        if (i >= n || i >= m || S[i] != T[i]) { cout << (i + 1) << "\n"; return 0; }
    }
    cout << 0 << "\n";
    return 0;
}
