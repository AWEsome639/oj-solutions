#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static const int MAXN = 500005;

long long fact[MAXN], invFact[MAXN];

long long power(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invFact[k] % MOD * invFact[n - k] % MOD;
}

int main() {
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[MAXN - 1] = power(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; i--) invFact[i] = invFact[i + 1] * (i + 1) % MOD;

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    long long P;
    cin >> T >> P;
    while (T--) {
        int N, M;
        cin >> N >> M;
        int n = N + M;
        long long denom = C(n, N);
        long long invDen = power(denom, MOD - 2);
        long long ans = ((long long)N - M) % MOD;
        if (ans < 0) ans += MOD;
        for (int k = 1; k <= M; k++) {
            long long ways = C(n, N + k);
            ans = (ans + ways * invDen) % MOD;
        }
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(MAXN + sum M), Memory: O(MAXN)
