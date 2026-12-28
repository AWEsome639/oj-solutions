#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<int> c(N);
        for (int i = 0; i < N; ++i) cin >> c[i];
        int V = 1 << M;
        int maskAll = V - 1;
        vector<int> dp(V, 0);
        for (int v = 0; v < V; ++v) {
            if (v % c[0] != 0) dp[v] = 1;
        }
        for (int i = 1; i < N; ++i) {
            vector<int> f = dp;
            for (int bit = 0; bit < M; ++bit) {
                for (int s = 0; s < V; ++s) {
                    if (s & (1 << bit)) {
                        f[s] += f[s ^ (1 << bit)];
                        if (f[s] >= MOD) f[s] -= MOD;
                    }
                }
            }
            vector<int> ndp(V, 0);
            for (int v = 0; v < V; ++v) {
                if (v % c[i] != 0) {
                    int comp = maskAll ^ v;
                    ndp[v] = f[comp];
                }
            }
            dp.swap(ndp);
        }
        long long ans = 0;
        for (int v = 0; v < V; ++v) {
            ans += dp[v];
            if (ans >= MOD) ans -= MOD;
        }
        cout << ans % MOD << "\n";
    }
    return 0;
}
