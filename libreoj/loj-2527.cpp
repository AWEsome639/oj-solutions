#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1004535809;
const long long G = 3;

long long power(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void ntt(vector<long long> &a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        long long w = power(G, (MOD - 1) / len);
        if (invert) w = power(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long wn = 1;
            for (int j = 0; j < len / 2; j++) {
                long long u = a[i + j], v = a[i + j + len / 2] * wn % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                wn = wn * w % MOD;
            }
        }
    }
    if (invert) {
        long long invn = power(n, MOD - 2);
        for (long long &x : a) x = x * invn % MOD;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, S;
    cin >> N >> M >> S;
    vector<long long> W(M + 1);
    for (int i = 0; i <= M; i++) cin >> W[i];

    int J = min(M, N / S);

    // factorial N!
    long long FN = 1;
    for (int i = 1; i <= N; i++) FN = FN * i % MOD;
    long long invFN = power(FN, MOD - 2);

    // invfact[t_j] for t_j = N - S*j, j = 0..J
    vector<long long> invt(J + 1);
    invt[0] = invFN;
    {
        long long v = invFN;
        int target = N - S * J;
        for (int i = N; i >= target + 1; i--) {
            v = v * i % MOD;
            int t = i - 1;
            if ((N - t) % S == 0) {
                int j = (N - t) / S;
                if (j >= 0 && j <= J) invt[j] = v;
            }
        }
    }

    // small factorials up to max(M, S)
    int Fmax = max(M, S);
    vector<long long> fact(Fmax + 1), invfact(Fmax + 1);
    fact[0] = 1;
    for (int i = 1; i <= Fmax; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[M] = power(fact[M], MOD - 2);
    for (int i = M; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    long long invS = power(fact[S], MOD - 2);

    vector<long long> g(J + 1);
    for (int j = 0; j <= J; j++) {
        int t = N - S * j;
        long long comb = fact[M] * invfact[j] % MOD * invfact[M - j] % MOD;
        long long val = comb;
        val = val * FN % MOD;
        val = val * invt[j] % MOD;
        long long invSp = power(invS, j);
        val = val * invSp % MOD;
        long long pw = (M - j == 0 && t == 0) ? 1 : power(M - j, t);
        val = val * pw % MOD;
        g[j] = val;
    }

    // A_j = g(j) * j! ; D_j = (-1)^j / j!
    int len = 1;
    while (len < 2 * J + 1) len <<= 1;
    vector<long long> R(len, 0), D(len, 0);
    for (int j = 0; j <= J; j++) {
        long long Aj = g[j] * fact[j] % MOD;
        R[J - j] = Aj;
        long long Dj = invfact[j];
        if (j & 1) Dj = (MOD - Dj) % MOD;
        D[j] = Dj;
    }
    ntt(R, false);
    ntt(D, false);
    for (int i = 0; i < len; i++) R[i] = R[i] * D[i] % MOD;
    ntt(R, true);

    long long ans = 0;
    for (int k = 0; k <= J; k++) {
        long long fk = R[J - k] * invfact[k] % MOD;
        ans = (ans + W[k] * fk) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
