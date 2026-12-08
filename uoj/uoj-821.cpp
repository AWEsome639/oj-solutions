// UOJ #821 【UR #26】石子合并
// 结论（已对拍验证）：
//   位置 q 是"记录"当且仅当 a[q] >= max(a[1..q-1])（弱大于）。
//   非记录位置的颜色必须等于它左边最近的记录的颜色（窗口约束）。
//   连续且值相同的记录构成一个"块"；同一块内颜色必须单调不降（并列规则）。
//   答案 = 用 n 色给各块内单调不降地染色、且 n 色全用到的方案数
//        = sum_{k=0..n} (-1)^{n-k} C(n,k) prod_blocks C(k+s_i-1, s_i)
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

static inline ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, m, o;
    if (scanf("%d %d %d", &n, &m, &o) != 3) return 1;
    vector<int> a(m + 1);
    for (int i = 1; i <= m; i++) if (scanf("%d", &a[i]) != 1) return 1;

    // 1) 扫描记录，把"相邻同值的记录"并成一个块，块长 = sizes[i]
    vector<int> sizes;
    int mx = 0, lastRec = -1;
    for (int q = 1; q <= m; q++) {
        if (a[q] >= mx) {
            mx = a[q];
            if (!sizes.empty() && lastRec == a[q]) sizes.back()++;
            else sizes.push_back(1);
            lastRec = a[q];
        }
    }
    ll R = 0;
    for (size_t i = 0; i < sizes.size(); i++) R += sizes[i];
    if ((ll)n > R) { printf("0\n"); return 0; }   // 最多 R 个不同颜色

    // 2) 按块长分组（不同块长最多 O(sqrt(R)) 个）
    sort(sizes.begin(), sizes.end());
    vector<int> ds, dc;
    for (size_t i = 0; i < sizes.size(); i++) {
        if (!ds.empty() && ds.back() == sizes[i]) dc.back()++;
        else { ds.push_back(sizes[i]); dc.push_back(1); }
    }
    int B = (int)sizes.size();   // 块数

    // 3) 阶乘 / 逆元
    vector<ll> fact(n + 2), invfact(n + 2), inv(n + 2);
    fact[0] = 1;
    for (int i = 1; i <= n + 1; i++) fact[i] = fact[i - 1] * (ll)i % MOD;
    invfact[n + 1] = pw(fact[n + 1], MOD - 2);
    for (int i = n + 1; i >= 1; i--) invfact[i - 1] = invfact[i] * (ll)i % MOD;
    for (int i = 1; i <= n; i++) inv[i] = fact[i - 1] * invfact[i] % MOD;

    // 4) F[k] = prod_blocks (k + s_i)^cnt
    //    P(k) = prod_i C(k+s_i-1,s_i)，P(1)=1，P(k+1)=P(k)*F[k]/k^B
    vector<ll> F(n + 2, 1);
    for (size_t i = 0; i < ds.size(); i++) {
        int s = ds[i], c = dc[i];
        if (c == 1) { for (int k = 1; k <= n; k++) F[k] = F[k] * (ll)(k + s) % MOD; }
        else { for (int k = 1; k <= n; k++) F[k] = F[k] * pw(k + s, c) % MOD; }
    }

    // 5) 容斥求和
    ll P = 1, ans = 0, factn = fact[n];
    for (int k = 1; k <= n; k++) {
        ll comb = factn * invfact[k] % MOD * invfact[n - k] % MOD;
        ll term = comb * P % MOD;
        if ((n - k) & 1) { ans -= term; if (ans < 0) ans += MOD; }
        else { ans += term; if (ans >= MOD) ans -= MOD; }
        if (k < n) P = P * F[k] % MOD * pw(inv[k], B) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
