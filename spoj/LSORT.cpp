#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> P(N+1);
        vector<int> pos(N+1);
        for (int i = 1; i <= N; ++i) {
            cin >> P[i];
            pos[P[i]] = i;
        }
        // pref[v][p] = number of values <= v with position <= p
        vector<vector<int>> pref(N+1, vector<int>(N+1, 0));
        for (int v = 1; v <= N; ++v) {
            for (int p = 1; p <= N; ++p) {
                pref[v][p] = pref[v-1][p] + pref[v][p-1] - pref[v-1][p-1];
                if (pos[v] == p) pref[v][p]++;
            }
        }
        auto query = [&](int l, int r, int p) -> int {
            return pref[r][p] - pref[l-1][p];
        };
        // dp[l][r] = min cost after placing values interval [l,r] as the first len steps (Q = [l,r])
        const long long INF = (1LL << 62);
        vector<vector<long long>> dp(N + 2, vector<long long>(N + 2, INF));
        for (int v = 1; v <= N; ++v) dp[v][v] = 1LL * pos[v];
        for (int len = 1; len < N; ++len) {
            for (int l = 1; l + len - 1 <= N; ++l) {
                int r = l + len - 1;
                if (dp[l][r] >= INF) continue;
                if (l > 1) {
                    int v = l - 1;
                    int p = pos[v] - 1;
                    int inside = query(l, r, p);
                    long long x = 1LL + p - inside;
                    dp[l - 1][r] = min(dp[l - 1][r], dp[l][r] + 1LL * (len + 1) * x);
                }
                if (r < N) {
                    int v = r + 1;
                    int p = pos[v] - 1;
                    int inside = query(l, r, p);
                    long long x = 1LL + p - inside;
                    dp[l][r + 1] = min(dp[l][r + 1], dp[l][r] + 1LL * (len + 1) * x);
                }
            }
        }
        cout << dp[1][N] << "\n";
    }
    return 0;
}
