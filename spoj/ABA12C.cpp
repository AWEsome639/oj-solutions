#include <bits/stdc++.h>
using namespace std;
static const int INF = 1e9;
int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    string out;
    while (C--) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<int> p(K + 1);
        for (int i = 1; i <= K; ++i) scanf("%d", &p[i]);
        vector<vector<int>> dp(N + 1, vector<int>(K + 1, INF));
        dp[0][0] = 0;
        for (int c = 1; c <= N; ++c) {
            for (int w = 1; w <= K; ++w) {
                int best = INF;
                for (int x = 1; x <= w; ++x) {
                    if (p[x] == -1) continue;
                    if (dp[c - 1][w - x] + p[x] < best) best = dp[c - 1][w - x] + p[x];
                }
                dp[c][w] = best;
            }
        }
        int ans = INF;
        for (int c = 0; c <= N; ++c) ans = min(ans, dp[c][K]);
        out += (ans >= INF ? "-1" : to_string(ans));
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
