#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    int ans = 0;
    for (int i = 0; i < n;) {
        if (i + 1 < n && S[i] == '0' && S[i + 1] == '0') { ++ans; i += 2; }
        else { ++ans; i += 1; }
    }
    cout << ans << "\n";
    return 0;
}
