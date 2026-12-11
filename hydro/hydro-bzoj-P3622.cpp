// bzoj 3622 "There is nothing to be afraid of anymore" (hydro bzoj-P3622)
// n candies, n pills, all 2n energies distinct. Pair every candy with one pill.
// Let x = #pairs with candy > pill, y = #pairs with pill > candy; x + y = n.
// The task asks for x - y = k, so x = (n + k) / 2 and must be an integer.
//
// Sort candies and pills ascending. Let t[i] = #pills with energy < candy i.
// dp[j] = #ways to pick j disjoint winning pairs among the first i candies
// (candy i sorted by energy, two pointers give t[]).  The remaining n - j
// candies are paired to the remaining n - j pills freely: g[j] = dp[j]*(n-j)!.
// A pairing with exactly w wins is counted C(w, j) times in g[j], so binomial
// inversion gives the exact count:
//     answer = sum_{j>=x} (-1)^(j-x) * C(j,x) * g[j]   (mod 1e9+9).
#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

static const int MAXN = 2005;
static const ll MOD = 1000000009LL;

int a[MAXN], b[MAXN], t[MAXN];
ll dp[MAXN], fact[MAXN], invFact[MAXN];

static ll powerMod(ll base, ll exp) {
    ll r = 1 % MOD;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) r = r * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return r;
}

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &b[i]) != 1) return 0;
    }
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);

    // x - y = k and x + y = n  =>  x = (n + k) / 2
    if (((n + k) & 1) != 0) {
        printf("0\n");
        return 0;
    }
    int x = (n + k) / 2;
    if (x < 0 || x > n) {
        printf("0\n");
        return 0;
    }

    // t[i]: number of pills strictly lighter than the i-th smallest candy
    int p = 0;
    for (int i = 1; i <= n; ++i) {
        while (p < n && b[p + 1] < a[i]) ++p;
        t[i] = p;
    }

    // dp[j]: ways to mark j disjoint winning pairs among candies 1..i
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        int lim = i < t[i] ? i : t[i];
        for (int j = lim; j >= 1; --j) {
            int avail = t[i] - (j - 1);  // pills left after the first j-1 marks
            if (avail <= 0) continue;
            dp[j] = (dp[j] + dp[j - 1] * (ll)avail) % MOD;
        }
    }

    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * (ll)i % MOD;
    invFact[n] = powerMod(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) invFact[i - 1] = invFact[i] * (ll)i % MOD;

    ll ans = 0;
    for (int j = x; j <= n; ++j) {
        ll g = dp[j] * fact[n - j] % MOD;                       // at least j designations
        ll c = fact[j] * invFact[x] % MOD * invFact[j - x] % MOD; // C(j, x)
        ll term = g * c % MOD;
        if (((j - x) & 1) == 0) ans = (ans + term) % MOD;
        else ans = (ans - term % MOD + MOD) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
