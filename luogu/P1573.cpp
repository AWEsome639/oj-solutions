// P1573 栈的操作 = 四柱汉诺塔（Frame-Stewart）
// 数列 a: 0,1,3,5,9,13,17,25,33,41,49,65,...  差分是 2^j 重复 (j+1) 次
// 令 T_j = j(j+1)/2，取最大的 j 使 T_j < n，则
//     a(n) = 1 + (n − T_j + j − 1) · 2^j
// 对 1e6+7 取模；n ≤ 2e9 ⇒ j ≤ 63246
#include <cstdio>
typedef long long ll;
static const ll MOD = 1000007;
static ll pw(ll b, ll e) {
    ll r = 1 % MOD; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main() {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    ll j = 0;
    while ((j + 1) * (j + 2) / 2 < n) ++j;    // 找最大的 j 使 T_j < n（T_j = j(j+1)/2）
    ll Tj = j * (j + 1) / 2;
    ll coef = (n - Tj + j - 1) % MOD;
    if (coef < 0) coef += MOD;
    ll ans = (1 + coef * pw(2, j)) % MOD;
    printf("%lld\n", ans);
    return 0;
}
