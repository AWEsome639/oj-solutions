#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n, W;
        cin >> n >> W;
        vector<int> a(n);
        int total = 0;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            total += a[i];
        }

        bitset<100005> dp;
        dp[0] = 1;
        for (int x : a) {
            dp |= (dp << x);
        }

        int best = total;
        for (int s = W; s <= total; ++s) {
            if (dp[s]) { best = s; break; }
        }
        cout << (best - W) << "\n";
    }
    return 0;
}
