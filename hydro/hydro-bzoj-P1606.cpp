#include <bits/stdc++.h>
using namespace std;

int main() {
    int c, h;
    if (!(cin >> c >> h)) return 0;
    vector<char> dp(c + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < h; ++i) {
        int v;
        cin >> v;
        if (v <= 0 || v > c) continue;
        for (int j = c; j >= v; --j) {
            if (dp[j - v]) dp[j] = 1;
        }
    }
    int ans = 0;
    for (int j = c; j >= 0; --j) {
        if (dp[j]) { ans = j; break; }
    }
    cout << ans << endl;
    return 0;
}
