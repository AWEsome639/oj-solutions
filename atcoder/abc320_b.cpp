#include <bits/stdc++.h>
using namespace std;
static bool isPal(const string& s, int l, int r) {
    while (l < r) { if (s[l] != s[r]) return false; ++l; --r; }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    int best = 1;
    for (int len = n; len >= 1; --len) {
        for (int i = 0; i + len <= n; ++i) {
            if (isPal(S, i, i + len - 1)) { cout << len << "\n"; return 0; }
        }
    }
    cout << best << "\n";
    return 0;
}
