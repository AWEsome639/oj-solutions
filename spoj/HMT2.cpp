#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007LL;

// t[n] = rooted unlabeled trees (A000081) via Euler transform recurrence
// u[n] = unrooted unlabeled trees = t[n] - (conv[n] - [n even] t[n/2]) / 2
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> inv(N + 2, 1), t(N + 2, 0), S(N + 2, 0);
    for (int i = 2; i <= N + 1; ++i) inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    t[1] = 1;
    for (int k = 1; k <= N; ++k) S[k] = 1; // d=1 contribution
    for (int n = 2; n <= N; ++n) {
        ll sum = 0;
        for (int k = 1; k <= n - 1; ++k) sum = (sum + S[k] * t[n - k]) % MOD;
        t[n] = sum * inv[n - 1] % MOD;
        ll add = (ll)n * t[n] % MOD;
        for (int k = n; k <= N; k += n) S[k] = (S[k] + add) % MOD;
    }
    ll conv = 0;
    for (int i = 1; i <= N - 1; ++i) conv = (conv + t[i] * t[N - i]) % MOD;
    ll sub = conv;
    if (N % 2 == 0) { sub = (sub - t[N / 2] + MOD) % MOD; }
    ll inv2 = (MOD + 1) / 2;
    ll ans = (t[N] - sub * inv2) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
