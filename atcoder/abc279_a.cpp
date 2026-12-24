#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int ans = 0;
    for (char c : S) ans += (c == 'v' ? 1 : 2);
    cout << ans << "\n";
    return 0;
}
