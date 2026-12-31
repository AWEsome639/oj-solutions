#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 998244353;

long long modpow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<long long> fact(N + 1), inv_fact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * (long long)i % MOD;
    inv_fact[N] = modpow(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv_fact[i - 1] = inv_fact[i] * (long long)i % MOD;
    long long sumA = 0, sumSq = 0;
    for (int i = 0; i < N; i++) {
        long long a; cin >> a;
        a %= MOD;
        sumA = (sumA + a) % MOD;
        sumSq = (sumSq + a * a) % MOD;
    }
    long long pairSum = (sumA * sumA % MOD - sumSq + MOD) % MOD;
    pairSum = pairSum * modpow(2, MOD - 2) % MOD;
    long long c1 = 0, c2 = 0;
    if (K >= 1 && N - 1 >= K - 1) {
        long long n = N - 1, k = K - 1;
        if (k >= 0 && k <= n) c1 = fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
    }
    if (K >= 2 && N - 2 >= K - 2) {
        long long n = N - 2, k = K - 2;
        if (k >= 0 && k <= n) c2 = fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
    }
    long long ans = (c1 % MOD) * sumSq % MOD;
    ans = (ans + 2LL % MOD * c2 % MOD * pairSum) % MOD;
    cout << ans % MOD << "\n";
    return 0;
}
