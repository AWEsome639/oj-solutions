#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<int> b(n), c(m);
        for (int i = 0; i < n; ++i) cin >> b[i];
        for (int i = 0; i < m; ++i) cin >> c[i];
        sort(c.begin(), c.end());
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            int need = k - b[i];
            int cnt = upper_bound(c.begin(), c.end(), need) - c.begin();
            ans += cnt;
        }
        cout << ans << '\n';
    }
    return 0;
}