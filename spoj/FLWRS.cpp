#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long M;
    if (!(cin >> N)) return 0;
    cin >> M;

    // Build binomial coefficients modulo M. M may be composite, so use Pascal's triangle.
    vector<vector<int>> C(N + 1, vector<int>(N + 1, 0));
    C[0][0] = (int)(1 % M);
    for (int i = 1; i <= N; ++i) {
        C[i][0] = (int)(1 % M);
        for (int j = 1; j <= i; ++j) {
            long long v = (long long)C[i - 1][j - 1] + C[i - 1][j];
            C[i][j] = (int)(v % M);
        }
    }

    vector<long long> fact(N + 1), pow2(N + 1);
    fact[0] = 1 % M;
    for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % M;

    pow2[0] = 1 % M;
    for (int i = 1; i <= N; ++i) pow2[i] = pow2[i - 1] * 2 % M;

    // Inclusion-exclusion over the N-1 original adjacencies.
    // Choose k of them forming r runs: C(k-1,r-1) * C(N-k,r) ways.
    // Each run of chosen edges contributes a factor 2 for the block's internal order.
    long long ans = fact[N] % M;  // k = 0 term
    for (int k = 1; k <= N - 1; ++k) {
        long long inner = 0;
        int lim = min(k, N - k);
        for (int r = 1; r <= lim; ++r) {
            long long ways = (long long)C[k - 1][r - 1] * C[N - k][r] % M;
            ways = ways * pow2[r] % M;
            inner += ways;
            if (inner >= M) inner -= M;
        }
        long long term = fact[N - k] * inner % M;
        if (k & 1) {
            ans = (ans - term + M) % M;
        } else {
            ans = (ans + term) % M;
        }
    }

    cout << ans % M << "\n";
    return 0;
}
