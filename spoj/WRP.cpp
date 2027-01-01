#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 100005;

long long fact[MAXN], invfact[MAXN];

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN - 1] = modpow(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; i--) invfact[i] = invfact[i + 1] * (i + 1) % MOD;
}

long long C(int n, int k) {
    if (n < 0 || k < 0 || n < k) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();

    int T;
    cin >> T;
    while (T--) {
        long long N, K, M;
        cin >> N >> K >> M;

        if (K <= 0 || N < K) { cout << 0 << '\n'; continue; }
        if (K * M < N) { cout << 0 << '\n'; continue; }

        long long S = N - K;               // sum of z_i = x_i - 1
        long long ans = 0;
        for (long long j = 0; j * M <= S; j++) {
            long long ways = C((int)K, (int)j) * C((int)(S - j * M + K - 1), (int)(K - 1)) % MOD;
            if (j & 1) ans = (ans - ways + MOD) % MOD;
            else ans = (ans + ways) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
