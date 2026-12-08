// UOJ #770 【UER #11】切割冰片
// 标准 IO + main。模型：
//   竖激光 i(1..m) 终值 t_i，横激光 j(1..n) 终值 r_j；竖 i 被"已激活且 r_j>=i 的最小 j"挡住。
//   结论：不同切割结果 <=> 不同 (t,r)；且合法 t 恰为：t 关于 i 单调不降、t_i ∈ {j: min(l_j,m)>=i} ∪ {INF}。
//   故答案 = 非降序列计数：f_i[j] = [min(l_j,m)>=i] * sum_{j'<=j} f_{i-1}[j']，INF 槽为总和。
//   m 达 1e9：按 cap_j=min(l_j,m) 的取值分段，段内掩码不变，(掩码·前缀) 的 len 次幂用二项式卷积 O(s^2) 跳过。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cassert>

typedef long long ll;
static const ll MOD = 998244353;

static int n;
static ll m;
static ll cap[505];          // cap[j-1] = min(l_j, m)，j=1..n；槽位: 0..n-1 <=> 值 j；槽位 n <=> INF
static ll f[505], g[505];
static ll invv[505];
static ll comp[505], outc[505];
static int alive[505];

static ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    if (scanf("%lld %d", &m, &n) != 2) return 0;
    assert(n >= 1 && n <= 500);
    assert(m >= 1 && m <= 1000000000LL);
    for (int j = 1; j <= n; j++) {
        ll v; if (scanf("%lld", &v) != 1) return 0;
        cap[j - 1] = (v < m) ? v : m;             // min(l_j, m)
    }
    for (int k = 1; k <= n + 1; k++) invv[k] = pw((ll)k, MOD - 2);

    // 去重排序 cap，得到分段端点
    static ll d[505]; int dc = 0;
    for (int j = 0; j < n; j++) d[j] = cap[j];
    std::sort(d, d + n);
    { int k = 0; for (int j = 0; j < n; j++) if (j == 0 || d[j] != d[j - 1]) d[k++] = d[j]; dc = k; }

    memset(f, 0, sizeof(f));
    f[0] = 1;                                     // 种子：位置 1 允许任意值 <=> delta 于最小槽
    ll prev = 0;
    for (int it = 0; it < dc; it++) {
        ll lo = prev + 1, hi = (d[it] < m) ? d[it] : m;
        prev = d[it];
        if (lo > m) break;
        if (lo > hi) continue;
        ll len = hi - lo + 1;
        // 第一步：全体前缀，随后按当前掩码清零
        ll acc = 0;
        for (int s = 0; s <= n; s++) {
            acc += f[s]; if (acc >= MOD) acc -= MOD;
            int ok = (s == n) || (cap[s] >= lo);
            g[s] = ok ? acc : 0;
        }
        ll t = len - 1;                            // 剩下 t 步：只在前缀和(存活槽)上做幂
        if (t > 0) {
            int sz = 0;
            for (int s = 0; s <= n; s++) if (s == n || cap[s] >= lo) alive[sz++] = s;
            for (int r = 0; r < sz; r++) comp[r] = g[alive[r]];
            ll c[506]; c[0] = 1;
            for (int k = 1; k < sz; k++)
                c[k] = c[k - 1] * ((t + k - 1) % MOD) % MOD * invv[k] % MOD;
            for (int r = 0; r < sz; r++) {
                ll tot = 0;
                for (int k = 0; k <= r; k++) {
                    tot += c[k] * comp[r - k] % MOD;      // < 2*MOD，不溢出
                    if (tot >= MOD) tot -= MOD;
                }
                outc[r] = tot;
            }
            for (int s = 0; s <= n; s++) g[s] = 0;
            for (int r = 0; r < sz; r++) g[alive[r]] = outc[r];
        }
        memcpy(f, g, sizeof(ll) * (n + 1));
        if (hi == m) break;
    }
    ll ans = 0;
    for (int s = 0; s <= n; s++) { ans += f[s]; if (ans >= MOD) ans -= MOD; }
    printf("%lld\n", ans % MOD);
    return 0;
}
