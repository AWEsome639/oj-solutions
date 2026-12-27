#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    int full = (1 << M) - 1;

    vector<int> freq(1 << M, 0);

    // Read boxes and build freq[mask]
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        int mask = 0;
        for (int j = 0; j < K; ++j) {
            int t;
            cin >> t;
            --t; // 0-based
            mask |= (1 << t);
        }
        freq[mask]++;
    }

    // SOS DP: F[U] = sum_{mask subset U} freq[mask]
    vector<int> F(1 << M, 0);
    for (int mask = 0; mask <= full; ++mask) {
        F[mask] = freq[mask];
    }
    for (int i = 0; i < M; ++i) {
        for (int mask = 0; mask <= full; ++mask) {
            if (mask & (1 << i)) {
                F[mask] = (F[mask] + F[mask ^ (1 << i)]) % MOD;
            }
        }
    }

    // Precompute pow2[0..N]
    vector<int> pow2(N + 1, 1);
    for (int i = 1; i <= N; ++i) {
        pow2[i] = (pow2[i - 1] * 2LL) % MOD;
    }

    int ans = 0;
    // Inclusion-Exclusion over T: missing toys
    for (int T = 0; T <= full; ++T) {
        int cnt = F[full ^ T];
        int sign = (__builtin_popcount(T) & 1) ? MOD - 1 : 1;
        int add = (1LL * sign * pow2[cnt]) % MOD;
        ans = (ans + add) % MOD;
    }

    // Remove empty subset (if needed, but the formula already excludes it)
    // Output answer
    cout << ans << '\n';
    return 0;
}
