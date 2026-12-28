#include <bits/stdc++.h>
using namespace std;

const long long MOD = 100000007LL;
const int MAXN = 1005;

long long fact[MAXN], invfact[MAXN], invnum[MAXN];
int phi[MAXN];

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long binom(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n - r] % MOD;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN - 1] = modpow(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
    for (int i = 1; i < MAXN; i++) invnum[i] = modpow(i, MOD - 2);

    for (int i = 1; i < MAXN; i++) phi[i] = i;
    for (int i = 2; i < MAXN; i++) {
        if (phi[i] == i) {
            for (int j = i; j < MAXN; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }
}

long long F(int d, int K) {
    if (K == 0) return (d >= 1) ? 1 : 0; // only all men
    long long ans = 0;
    for (int m = 1; m <= d; m++) {
        int target = d - m;
        long long Cm = 0;
        int maxj = target / (K + 1);
        for (int j = 0; j <= maxj; j++) {
            long long term = binom(m, j) * binom(d - j * (K + 1) - 1, m - 1) % MOD;
            if (j & 1) Cm = (Cm - term + MOD) % MOD;
            else Cm = (Cm + term) % MOD;
        }
        long long add = (long long)d * invnum[m] % MOD * Cm % MOD;
        ans = (ans + add) % MOD;
    }
    return ans;
}

long long G(int d, int N, int K) {
    long long res = F(d, K);
    if (N <= K) res = (res + 1) % MOD;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;
        if (K == 0) {
            cout << 1 << "\n";
            continue;
        }
        long long sum = 0;
        for (int d = 1; d <= N; d++) {
            if (N % d == 0) {
                long long coef = phi[N / d];
                long long gd = G(d, N, K);
                sum = (sum + coef * gd) % MOD;
            }
        }
        long long ans = sum * invnum[N] % MOD;
        cout << ans << "\n";
    }
    return 0;
}
