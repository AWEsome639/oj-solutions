#include <bits/stdc++.h>
// 6040: count ordered binary matrix pairs (A, B) with AB = C over GF(2),
// modulo 1e9+7. Let r = rank(C). For an image U of dimension a >= r containing
// im(C), the number of matrices with image exactly U is the number of
// surjective maps onto U: prod_{i=0}^{a-1} (2^N - 2^i). For each such A, the
// solutions B form an affine space of dimension N(N-a), size 2^{N(N-a)}.
// The number of a-dimensional subspaces containing a fixed r-space is the
// Gaussian binomial [N-r choose a-r]_2.
using namespace std;

const long long MOD = 1000000007;

long long pw(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<bitset<2000>> row(N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int x; cin >> x;
            row[i][j] = x;
        }
    }

    // rank over GF(2)
    int r = 0;
    vector<int> pivotCol(N, -1);
    for (int col = 0; col < N; col++) {
        int sel = -1;
        for (int i = r; i < N; i++) if (row[i][col]) { sel = i; break; }
        if (sel == -1) continue;
        swap(row[r], row[sel]);
        for (int i = 0; i < N; i++) if (i != r && row[i][col]) row[i] ^= row[r];
        pivotCol[r] = col;
        r++;
    }

    vector<long long> pow2(N + 1);
    pow2[0] = 1;
    for (int i = 1; i <= N; i++) pow2[i] = pow2[i - 1] * 2 % MOD;

    // S(a): surjective maps onto a fixed a-space
    vector<long long> S(N + 1, 1);
    for (int a = 1; a <= N; a++) {
        S[a] = S[a - 1] * ((pow2[N] - pow2[a - 1] + MOD) % MOD) % MOD;
    }

    // Gaussian binomial [N-r choose k]_2
    int M = N - r;
    vector<long long> G(N + 1, 0);
    G[0] = 1;
    for (int k = 1; k <= M; k++) {
        long long num = (pow2[M - k + 1] - 1 + MOD) % MOD;
        long long den = (pow2[k] - 1 + MOD) % MOD;
        G[k] = G[k - 1] * num % MOD * pw(den, MOD - 2) % MOD;
    }

    long long ans = 0;
    for (int a = r; a <= N; a++) {
        int k = a - r;
        long long ways = G[k] * S[a] % MOD;
        ways = ways * pw(2, (long long)N * (N - a)) % MOD;
        ans = (ans + ways) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
