#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    bool ok = true;
    for (int i = 1; i < 16; i += 2) if (S[i] != '0') { ok = false; break; }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
