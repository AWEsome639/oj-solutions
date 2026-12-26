#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000007LL;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    ll a, b, c, d;
    scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
    if (n <= 0 || k <= 0) { printf("0\n"); return 0; }
    int N = n - 1, K = k - 1;
    int maxv = N + K + 1;
    vector<int> inv(maxv + 1);
    inv[1] = 1;
    for (int i = 2; i <= maxv; i++) {
        inv[i] = (int)(MOD - (MOD / i) * (ll)inv[MOD % i] % MOD);
    }
    // c_1 = C(N+K, K)
    ll c1 = 1;
    // C(N+K, K) = prod_{j=1..K} (N+j)/j
    for (int j = 1; j <= K; j++) {
        c1 = c1 * ((N + j) % MOD) % MOD * inv[j] % MOD;
    }
    ll p = a;
    ll coef = c1;
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = (ans + coef * (p % MOD)) % MOD;
        if (i == n) break;
        // c_{i+1} = c_i * (N-i+1) / (N-i+K+1)
        ll num = N - i + 1;
        ll den = N - i + K + 1;
        coef = coef * (num % MOD) % MOD * inv[den] % MOD;
        p = (p * b + c) % d;
    }
    printf("%lld\n", ans);
    return 0;
}
