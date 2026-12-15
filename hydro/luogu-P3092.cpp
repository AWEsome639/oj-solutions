#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int K, N;
    if (!(cin >> K >> N)) return 0;

    vector<long long> coins(K);
    long long total = 0;
    for (int i = 0; i < K; ++i) {
        cin >> coins[i];
        total += coins[i];
    }

    vector<long long> pref(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        long long x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }

    const int FULL = 1 << K;
    vector<int> dp(FULL, -1);
    dp[0] = 0;

    for (int mask = 0; mask < FULL; ++mask) {
        int pos = dp[mask];
        if (pos < 0 || pos == N) continue;

        for (int i = 0; i < K; ++i) {
            if (mask & (1 << i)) continue;

            int lo = pos, hi = N, best = pos;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (pref[mid] - pref[pos] <= coins[i]) {
                    best = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }

            int nextMask = mask | (1 << i);
            if (best > dp[nextMask]) {
                dp[nextMask] = best;
            }
        }
    }

    long long answer = -1;

    for (int mask = 0; mask < FULL; ++mask) {
        if (dp[mask] != N) continue;

        long long used = 0;
        for (int i = 0; i < K; ++i) {
            if (mask & (1 << i)) {
                used += coins[i];
            }
        }

        answer = max(answer, total - used);
    }

    cout << answer << '\n';
    return 0;
}
