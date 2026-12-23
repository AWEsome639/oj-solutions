#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long fact[16];
    fact[0] = 1;
    for (int i = 1; i <= 15; ++i) fact[i] = fact[i - 1] * i;

    long long comb[16][16];
    memset(comb, 0, sizeof(comb));
    for (int i = 0; i <= 15; ++i) {
        comb[i][0] = comb[i][i] = 1;
        for (int j = 1; j < i; ++j)
            comb[i][j] = comb[i - 1][j - 1] + comb[i - 1][j];
    }

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int n;
        cin >> n;

        vector<int> cnt(n, 0);
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            ++cnt[x];
        }

        vector<int> c;
        for (int v = 0; v < n; ++v)
            if (cnt[v] > 0) c.push_back(cnt[v]);

        int m = (int)c.size();
        vector<int> take(m, 0);
        long long ans = 0;

        function<void(int, int, long long)> dfs = [&](int idx, int chosen, long long ways) {
            if (idx == m) {
                long long mult = fact[n - chosen];
                for (int j = 0; j < m; ++j)
                    mult /= fact[c[j] - take[j]];

                long long term = ways * mult;
                if (chosen & 1) ans -= term;
                else ans += term;
                return;
            }

            for (int k = 0; k <= c[idx]; ++k) {
                take[idx] = k;
                dfs(idx + 1, chosen + k, ways * comb[c[idx]][k]);
            }
            take[idx] = 0;
        };

        dfs(0, 0, 1);
        cout << ans << '\n';
    }

    return 0;
}
