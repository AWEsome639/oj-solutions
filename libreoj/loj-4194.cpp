#include <bits/stdc++.h>
using namespace std;

// BalticOI 2024 Day1 "Trains"
// dp[i] = 1 + sum_{t=1..L} dp[i + t*d[i]],  L = min(x[i], (N-i)/d[i])
// small d: O(1) query via suffix sums over residue classes mod d
// large d: enumerate the (few) successors
// key boundary: when L == 0 (d[i]==0, x[i]==0, or i+d[i] > N) there is no
// successor at all, so sum must stay 0.  The old code still read F[b][i+b]
// there, which is an out-of-bounds read for i+b > N and produced garbage.

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> d(N + 1), x(N + 1);
    for (int i = 1; i <= N; i++) scanf("%lld%lld", &d[i], &x[i]);

    const int MOD = 1000000007;
    const int B = 80;
    // F[b][j] = sum of dp[k] for k >= j with k == j (mod b), taken mod MOD
    vector<vector<int>> F(B + 1, vector<int>(N + 2, 0));
    vector<int> dp(N + 2, 0);

    for (int i = N; i >= 1; i--) {
        long long L = 0;
        if (d[i] > 0) L = min(x[i], (long long)((N - i) / d[i]));

        long long sum = 0;
        if (L > 0) {
            if (d[i] <= B) {
                int b = (int)d[i];
                int first = i + b;                 // L >= 1 implies first <= N
                int after = i + (int)(L * b) + b;  // one past the last taken index
                sum = F[b][first];
                if (after <= N) sum -= F[b][after];
            } else {
                for (long long t = 1; t <= L; t++) sum += dp[i + (int)(t * d[i])];
            }
            sum %= MOD;
            if (sum < 0) sum += MOD;
        }

        dp[i] = (int)((1 + sum) % MOD);

        for (int b = 1; b <= B; b++) {
            int nxt = i + b;
            F[b][i] = (int)((dp[i] + (long long)(nxt <= N ? F[b][nxt] : 0)) % MOD);
        }
    }

    printf("%d\n", dp[1]);
    return 0;
}
// Time: O(N*B + N^2/(2B)) => ~7e7 ops at N=1e5, B=80; Memory: O(N*B) = 32.4 MB
