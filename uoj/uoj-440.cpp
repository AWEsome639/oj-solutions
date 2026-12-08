#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
ll pw(ll b, ll e) { b %= MOD; ll r = 1 % MOD; while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    ll n, m;
    if (scanf("%lld %lld", &n, &m) != 2) return 0;
    if (n > m) { ll t = n; n = m; m = t; }
    ll ans;
    if (n == 1) {
        ans = pw(2, m);
    } else if (n == 2) {
        ans = 4 % MOD * pw(3, m - 1) % MOD;
    } else if (n == 3) {
        ans = 112 % MOD * pw(3, m - 3) % MOD;
    } else if (n > 8) {
        return 0; // 限制与约定保证 n<=8，题面无此数据，不写 placebo 分支
    } else {
        // n in [4,8]; D[n] = number of valid fillings of the n x n board
        ll D[9] = {0, 0, 0, 0, 912, 7136, 56768, 453504, 3626752};
        ll d = D[n] % MOD;
        if (m == n) {
            ans = d;
        } else {
            ll E = ((d - pw(2, n)) % MOD + MOD) % MOD; // diagonal offset 2^n removed
            ans = E * pw(3, m - n) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
