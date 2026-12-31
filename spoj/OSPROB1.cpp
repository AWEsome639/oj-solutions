#include <cstdio>

int n;
long long w[128];
long long S[128];
long long dp[128];
long long prefMax[128];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        scanf("%d", &n);
        for (int i = 1; i <= n; i++) scanf("%lld", &w[i]);
        S[0] = 0;
        for (int i = 1; i <= n; i++) S[i] = S[i - 1] + w[i];
        dp[0] = 0;
        prefMax[0] = 0;
        for (int j = 1; j <= n; j++) dp[j] = -1;
        for (int j = 1; j <= n; j++) {
            for (int k = 0; k <= j; k++) {
                long long T = S[j] - S[k];
                long long need = S[k] - T;   /* require S[p] < need */
                if (S[0] >= need) continue;
                int lo = 0, hi = k, ans = -1;
                while (lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    if (S[mid] < need) { ans = mid; lo = mid + 1; }
                    else hi = mid - 1;
                }
                if (ans < 0) continue;
                if (prefMax[ans] < 0) continue;
                long long cand = prefMax[ans] + T;
                if (cand > dp[j]) dp[j] = cand;
            }
            long long pm = (j > 0 && dp[j] > prefMax[j - 1]) ? dp[j] : prefMax[j - 1];
            prefMax[j] = pm;
        }
        long long mine = (dp[n] < 0) ? 0 : dp[n];
        printf("%lld %lld\n", S[n] - mine, mine);
    }
    return 0;
}
