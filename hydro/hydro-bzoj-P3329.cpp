#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static const ll MOD = 1000000007LL;
static ll fibMod(ull n, ll &nextVal) {
    if (n == 0) { nextVal = 1; return 0; }
    ll a, b;
    ll x = fibMod(n >> 1, b);
    a = x;
    ll two_b_minus_a = (2 * b % MOD - a + MOD) % MOD;
    ll c = a * two_b_minus_a % MOD;
    ll d = (a * a % MOD + b * b % MOD) % MOD;
    if (n & 1ULL) { nextVal = (c + d) % MOD; return d; }
    nextVal = d; return c;
}
static long long countNoAdj(ll n) {
    if (n <= 0) return 0;
    int bits[70], len = 0;
    ull x = (ull)n;
    while (x > 0) { bits[len++] = (int)(x & 1ULL); x >>= 1; }
    reverse(bits, bits + len);
    ll dp[2][2] = {{0, 0}, {0, 0}};
    dp[0][1] = 1; // tight=1, prev=0
    for (int pos = 0; pos < len; pos++) {
        ll ndp[2][2] = {{0, 0}, {0, 0}};
        for (int prev = 0; prev < 2; prev++) {
            for (int tight = 0; tight < 2; tight++) {
                ll ways = dp[prev][tight];
                if (!ways) continue;
                int lim = tight ? bits[pos] : 1;
                for (int b = 0; b <= lim; b++) {
                    if (prev == 1 && b == 1) continue;
                    int ntight = tight && (b == lim);
                    ndp[b][ntight] += ways;
                }
            }
        }
        for (int p = 0; p < 2; p++) for (int t = 0; t < 2; t++) dp[p][t] = ndp[p][t];
    }
    ll total = 0;
    for (int p = 0; p < 2; p++) for (int t = 0; t < 2; t++) total += dp[p][t];
    return total - 1; // exclude 0
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ll n;
        cin >> n;
        cout << countNoAdj(n) << "\n";
        ll nxt;
        ll f = fibMod((ull)n + 2ULL, nxt);
        cout << f % MOD << "\n";
    }
    return 0;
}
