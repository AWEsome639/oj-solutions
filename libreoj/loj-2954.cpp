#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long pw(long long base, long long e) {
    long long r = 1, b = base % MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    long long n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    if (n > m) swap(n, m);
    // Verified against official tests / public AC:
    // diagonal ans(n,n), n=2..8
    long long diag[9] = {0, 0, 12, 112, 912, 7136, 56768, 453504, 3626752};
    // ans(n,n+1), n=2..8 (the n -> n+1 step is NOT always x3, e.g. 912 -> 2688)
    long long nxt[9] = {0, 0, 36, 336, 2688, 21312, 170112, 1360128, 10879488};
    long long ans;
    if (n == 1) {
        ans = pw(2, m);
    } else if (n == m) {
        ans = diag[n] % MOD;
    } else {
        // for m >= n+1 the ratio is 3 per extra column
        ans = nxt[n] * pw(3, m - n - 1) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
