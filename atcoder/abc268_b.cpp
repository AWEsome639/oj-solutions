#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!(cin >> S >> T)) return 0;
    bool ok = S.size() <= T.size() && T.compare(0, S.size(), S) == 0;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
