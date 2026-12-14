#include <bits/stdc++.h>
using namespace std;

int N, M, K;

long long segCost(long long s) { return s * (s + 1) / 2; }

long long C(long long t, int g) {
    if (t == 0) return 0;
    int seg = g + 1;
    if (seg >= t) return t;
    long long q = t / seg, rem = t % seg;
    return rem * segCost(q + 1) + (seg - rem) * segCost(q);
}

int main() {
    scanf("%d %d %d", &N, &M, &K);
    vector<long long> cnt(M + 1, 0);
    for (int i = 0; i < N; i++) {
        int b;
        scanf("%d", &b);
        cnt[b]++;
    }

    const long long INF = LLONG_MAX / 4;
    vector<long long> dp(K + 1, INF);
    dp[0] = 0;

    for (int b = 1; b <= M; b++) {
        long long t = cnt[b];
        vector<long long> ndp(K + 1, INF);
        int maxG = (int)min<long long>(K, max(0LL, t - 1));
        for (int j = 0; j <= K; j++) {
            for (int g = 0; g <= maxG && g <= j; g++) {
                if (dp[j - g] >= INF) continue;
                long long val = dp[j - g] + C(t, g);
                if (val < ndp[j]) ndp[j] = val;
            }
        }
        dp = ndp;
    }

    long long ans = INF;
    for (int j = 0; j <= K; j++) ans = min(ans, dp[j]);
    printf("%lld\n", ans);
    return 0;
}
// Time: O(M*K^2), Memory: O(K)
