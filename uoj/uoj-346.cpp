// UOJ #346 【清华集训2017】某位歌姬的故事
// 标准 IO + main。计数：h_i in [1,A]，Q 条 max(l..r)=m 的限制。
// 模型：B_p = min 覆盖 m（未覆盖 = A）；S_v = {p: B_p=v}；各 S_v 独立。
// 每个 v 内：极小区间链 + 前缀命中状态 DP + 压缩段长幂。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll pw(ll b, ll e) {
    b %= MOD; if (b < 0) b += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

struct Con { ll l, r, m; };

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (T < 1 || T > 20) abort();            // 超限即 abort
    vector<ll> xs;
    while (T--) {
        ll n, A; int Q;
        if (scanf("%lld %d %lld", &n, &Q, &A) != 3) abort();
        if (n < 1 || n > 900000000LL) abort();
        if (Q < 0 || Q > 500) abort();
        if (A < 1 || A > 900000000LL) abort();
        vector<Con> cs((size_t)Q);
        xs.clear(); xs.reserve((size_t)2 * Q + 4);
        xs.push_back(1); xs.push_back(n + 1);
        for (int i = 0; i < Q; i++) {
            ll l, r, m;
            if (scanf("%lld %lld %lld", &l, &r, &m) != 3) abort();
            if (!(1 <= l && l <= r && r <= n)) abort();
            if (!(1 <= m && m <= A)) abort();
            cs[(size_t)i] = Con{l, r, m};
            xs.push_back(l); xs.push_back(r + 1);
        }
        // 去重区间（同值重复不影响）
        sort(cs.begin(), cs.end(), [](const Con& a, const Con& b) {
            if (a.l != b.l) return a.l < b.l;
            if (a.r != b.r) return a.r < b.r;
            return a.m < b.m;
        });
        // 压缩坐标
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int S = (int)xs.size() - 1;          // 段数
        // 每段的覆盖集合 min m（INF 表示未覆盖）
        const ll INF = LLONG_MAX;
        vector<ll> segMin((size_t)S, INF);
        for (int s = 0; s < S; s++) {
            ll x = xs[(size_t)s], y = xs[(size_t)s + 1] - 1;
            ll mn = INF;
            for (int i = 0; i < Q; i++) {
                if (cs[(size_t)i].l <= x && y <= cs[(size_t)i].r) {
                    if (cs[(size_t)i].m < mn) mn = cs[(size_t)i].m;
                }
            }
            segMin[(size_t)s] = mn;
        }
        // 收集出现的 m 值
        vector<ll> vals;
        for (int i = 0; i < Q; i++) vals.push_back(cs[(size_t)i].m);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        ll ans = 1;
        // 未覆盖段：A^{len}
        for (int s = 0; s < S && ans; s++) {
            if (segMin[(size_t)s] == INF)
                ans = ans * pw(A, xs[(size_t)s + 1] - xs[(size_t)s]) % MOD;
        }
        // 逐值处理 (不早退也要算，保持简单，直接遍历)
        for (size_t vi = 0; vi < vals.size(); vi++) {
            ll v = vals[vi];
            vector<Con> g;
            for (int i = 0; i < Q; i++)
                if (cs[(size_t)i].m == v) g.push_back(cs[(size_t)i]);
            // 去重
            sort(g.begin(), g.end(), [](const Con& a, const Con& b) {
                if (a.l != b.l) return a.l < b.l; return a.r < b.r;
            });
            g.erase(unique(g.begin(), g.end(), [](const Con& a, const Con& b) {
                return a.l == b.l && a.r == b.r;
            }), g.end());
            int gs = (int)g.size();
            // 删「包含别人的大区间」：i 冗余 iff ∃j: l_j>=l_i && r_j<=r_i && (l,r)不同
            vector<char> dead((size_t)gs, 0);
            for (int i = 0; i < gs; i++)
                for (int j = 0; j < gs; j++) {
                    if (i == j) continue;
                    if (g[(size_t)j].l >= g[(size_t)i].l && g[(size_t)j].r <= g[(size_t)i].r) { dead[(size_t)i] = 1; break; }
                }
            vector<Con> iv;
            for (int i = 0; i < gs; i++) if (!dead[(size_t)i]) iv.push_back(g[(size_t)i]);
            int s = (int)iv.size();
            if (s == 0) { ans = 0; break; }
            sort(iv.begin(), iv.end(), [](const Con& a, const Con& b) { return a.l < b.l; });
            for (int j = 1; j < s; j++) if (!(iv[(size_t)j - 1].r < iv[(size_t)j].r)) { ans = 0; break; }
            if (ans == 0) break;
            vector<char> isMine((size_t)S, 0);
            for (int k = 0; k < S; k++) if (segMin[(size_t)k] == v) isMine[(size_t)k] = 1;
            vector<ll> dp((size_t)s + 1, 0), ndp((size_t)s + 1, 0);
            dp[0] = 1;
            ll w = (v - 1) % MOD, pv = v % MOD;
            for (int k = 0; k < S && ans; k++) {
                if (!isMine[(size_t)k]) continue;
                ll x = xs[(size_t)k], L = xs[(size_t)k + 1] - x;
                int lo = s + 1, hi = 0;
                for (int j = 0; j < s; j++) {
                    if (iv[(size_t)j].r >= x && lo == s + 1) lo = j + 1;
                    if (iv[(size_t)j].l <= x) hi = j + 1;
                }
                if (lo > hi) {
                    // 该段只被「已删的包含型区间」覆盖（那些限制已被更小的同值区间蕴含），
                    // 位置仍属 S_v，可取 1..v 任意值：整段 × v^L。
                    for (int t = 0; t <= s; t++)
                        if (dp[(size_t)t]) dp[(size_t)t] = dp[(size_t)t] * pw(pv, L) % MOD;
                    continue;
                }
                ll pL = pw(pv, L), wL = pw(w, L), jw = (pL - wL + MOD) % MOD;
                fill(ndp.begin(), ndp.end(), 0);
                bool any = false;
                for (int t = 0; t <= s; t++) {
                    ll cur = dp[(size_t)t];
                    if (!cur) continue;
                    any = true;
                    if (t >= hi) {
                        ndp[(size_t)t] = (ndp[(size_t)t] + cur * pL) % MOD;
                    } else {
                        ndp[(size_t)t] = (ndp[(size_t)t] + cur * wL) % MOD;
                        if (lo <= t + 1) ndp[(size_t)hi] = (ndp[(size_t)hi] + cur * jw) % MOD;
                    }
                }
                if (!any) { ans = 0; break; }
                dp.swap(ndp);
            }
            if (ans == 0) break;
            ans = ans * dp[(size_t)s] % MOD;
        }
        printf("%lld\n", ans % MOD);
    }
    return 0;
}
