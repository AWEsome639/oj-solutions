#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    bool ok = true;
    for (int i = 0; i + 1 < (int)s.size(); ++i) if (s[i] <= s[i + 1]) { ok = false; break; }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
