#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m, q;
        cin >> n >> m >> q;

        vector<long long> rowColor(n + 1, 0), colColor(m + 1, 0);
        vector<int> rowTime(n + 1, 0), colTime(m + 1, 0);

        for (int t = 1; t <= q; ++t) {
            int opt, x;
            long long c;
            cin >> opt >> x >> c;
            if (opt == 0) {
                rowColor[x] = c;
                rowTime[x] = t;
            } else {
                colColor[x] = c;
                colTime[x] = t;
            }
        }

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                long long ans;
                if (rowTime[i] >= colTime[j]) {
                    ans = rowColor[i];
                } else {
                    ans = colColor[j];
                }
                cout << ans;
                if (j < m) cout << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
// Time: O(sum(nm + q)), Memory: O(n + m)
