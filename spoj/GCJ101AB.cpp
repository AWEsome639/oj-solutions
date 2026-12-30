#include <cstdio>
#include <cstring>

static const int V = 256;
static long long dp[2][V];
static const long long BIG = 1000000000000000LL;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        long long D, I, M;
        int N;
        scanf("%lld %lld %lld %d", &D, &I, &M, &N);
        static int a[1005];
        for (int i = 0; i < N; i++) scanf("%d", &a[i]);
        for (int v = 0; v < V; v++) dp[0][v] = 0;
        for (int i = 0; i < N; i++) {
            int cur = (i + 1) & 1, prv = i & 1;
            for (int v = 0; v < V; v++) dp[cur][v] = BIG;
            for (int v = 0; v < V; v++) {
                // delete this pixel
                if (dp[prv][v] < BIG) {
                    long long c = dp[prv][v] + D;
                    if (c < dp[cur][v]) dp[cur][v] = c;
                }
                // keep, possibly changing value to v, with insertions from u
                long long best = BIG;
                for (int u = 0; u < V; u++) {
                    if (dp[prv][u] >= BIG) continue;
                    long long diff = u > v ? u - v : v - u;
                    long long ins = 0;
                    if (M == 0) { if (diff != 0) ins = BIG; }
                    else if (diff > M) ins = I * ((diff + M - 1) / M - 1);
                    long long c = dp[prv][u] + ins;
                    if (c < best) best = c;
                }
                if (best < BIG) {
                    long long c = best + (a[i] > v ? a[i] - v : v - a[i]);
                    if (c < dp[cur][v]) dp[cur][v] = c;
                }
            }
        }
        long long ans = BIG;
        int last = N & 1;
        for (int v = 0; v < V; v++) if (dp[last][v] < ans) ans = dp[last][v];
        printf("Case #%d: %lld\n", tc, ans);
    }
    return 0;
}
