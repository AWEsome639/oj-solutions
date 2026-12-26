#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<long long> L(N), P(N);
    for (int i = 0; i < N; i++) {
        scanf("%lld %lld", &L[i], &P[i]);
    }

    // dp[k] = minimum total stamina to reach level (1 + k) after processing
    // some prefix of monsters, having fought exactly k monsters.
    // We process monsters one by one and update dp.
    // Since we must defeat the N-th monster, we need to fight it, so we
    // require that at the time we reach monster N, our level >= L[N-1].
    // We track dp as a map from number of fights to min stamina.

    // Actually, we can use a vector where index k = number of fights done.
    // Level = 1 + k. We only care about k up to N.
    const long long INF = (long long)4e18;
    vector<long long> dp(N + 1, INF);
    dp[0] = 0; // level 1, 0 fights, 0 stamina

    for (int i = 0; i < N; i++) {
        // Before processing monster i, we have dp state from previous monsters.
        // Monster i can be fought only if current level (1 + k) >= L[i].
        // If we fight it, we go from k to k+1, adding P[i] stamina.
        // We must process in order, so we update dp in reverse order of k
        // to avoid using the same monster twice.
        // But careful: we can only fight monster i if 1 + k >= L[i].
        // Also, if i == N-1 (the last monster), we MUST fight it.
        // So for the last monster, we only consider transitions where we fight.

        vector<long long> newdp = dp; // copy: option of not fighting (or cannot fight)

        for (int k = 0; k <= i; k++) { // at most i fights possible before monster i
            if (dp[k] == INF) continue;
            long long level = 1 + k;
            if (level >= L[i]) {
                // can fight
                if (i == N - 1) {
                    // must fight the last monster
                    // so we only allow the fight transition
                    // we will handle this by not copying the "not fight" option for last monster
                    // but we already copied dp to newdp; we need to fix this.
                    // Instead, we handle last monster separately below.
                } else {
                    if (dp[k] + P[i] < newdp[k + 1]) {
                        newdp[k + 1] = dp[k] + P[i];
                    }
                }
            }
        }

        if (i == N - 1) {
            // For the last monster, we must fight it if possible.
            // So we compute answer as min over k where level >= L[N-1] of dp[k] + P[N-1].
            long long ans = INF;
            for (int k = 0; k <= N - 1; k++) {
                if (dp[k] == INF) continue;
                long long level = 1 + k;
                if (level >= L[N - 1]) {
                    if (dp[k] + P[N - 1] < ans) {
                        ans = dp[k] + P[N - 1];
                    }
                }
            }
            if (ans == INF) {
                printf("-1\n");
            } else {
                printf("%lld\n", ans);
            }
            return 0;
        }

        dp = move(newdp);
    }

    // Should not reach here because we handle last monster inside loop.
    printf("-1\n");
    return 0;
}
