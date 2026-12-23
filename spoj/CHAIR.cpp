#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000003LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if (!(cin >> N)) return 0;
    cin >> K;

    if (K > N / 2) { cout << 0 << '\n'; return 0; }

    // Number of ways to pick K non-adjacent chairs on a cycle of N:
    // C(N-K, K) + C(N-K-1, K-1).  Use Pascal because MOD is not prime.
    vector<vector<long long>> C(N + 1, vector<long long>(N + 1, 0));
    C[0][0] = 1 % MOD;
    for (int n = 1; n <= N; ++n) {
        C[n][0] = 1 % MOD;
        for (int r = 1; r <= n; ++r) {
            C[n][r] = (C[n - 1][r - 1] + C[n - 1][r]) % MOD;
        }
    }

    long long ans = C[N - K][K];
    if (N - K - 1 >= K - 1 && K >= 1 && N - K - 1 >= 0) {
        ans = (ans + C[N - K - 1][K - 1]) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
