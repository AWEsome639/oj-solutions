#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n >> m) {
        vector<string> g(n + 1);
        for (int i = 1; i <= n; i++) {
            string s; cin >> s;
            g[i] = " " + s;
        }
        vector<vector<char>> good(n + 2, vector<char>(m + 2, 0));
        for (int p = 1; p <= n; p++) {
            int r1 = p, r2 = p % n + 1;
            for (int q = 1; q <= m; q++) {
                int c1 = q, c2 = q % m + 1;
                if (g[r1][c1] == g[r1][c2] && g[r1][c1] == g[r2][c1] &&
                    g[r1][c1] == g[r2][c2])
                    good[p][q] = 1;
            }
        }
        vector<int> rowGood(n + 2, 0), colGood(m + 2, 0);
        long long T = 0;
        for (int p = 1; p <= n; p++)
            for (int q = 1; q <= m; q++) {
                rowGood[p] += good[p][q];
                colGood[q] += good[p][q];
                T += good[p][q];
            }
        long long ans = 0;
        for (int p = 1; p <= n; p++)
            for (int q = 1; q <= m; q++) {
                long long cur = T - rowGood[p] - colGood[q] + good[p][q];
                ans = max(ans, cur);
            }
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(nm), Memory: O(nm)
