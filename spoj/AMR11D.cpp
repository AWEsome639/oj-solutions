#include <bits/stdc++.h>
using namespace std;
static const int INF = 1e9;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<int> a(N);
        for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
        sort(a.begin(), a.end());
        int target = N * (N - 1) / 2;
        int V = N;
        vector<vector<int>> dp(target + 1, vector<int>(V, INF));
        dp[0][0] = 0;
        for (int i = 1; i <= N; ++i) {
            vector<vector<int>> ndp(target + 1, vector<int>(V, INF));
            int minAllowed = i * (i - 1) / 2;
            for (int s = 0; s <= target; ++s) {
                int pref = INF;
                for (int b = 0; b < V; ++b) {
                    if (dp[s][b] < pref) pref = dp[s][b];
                    if (pref >= INF) continue;
                    int ns = s + b;
                    if (ns > target || ns < minAllowed) continue;
                    int cost = pref + abs(a[i - 1] - b);
                    if (cost < ndp[ns][b]) ndp[ns][b] = cost;
                }
            }
            dp.swap(ndp);
        }
        int ans = INF;
        for (int b = 0; b < V; ++b) ans = min(ans, dp[target][b]);
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
