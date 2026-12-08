// UOJ 181 【UR #12】密码锁
// 做法：
//   完全图每条边 (i,j)(i<j) 以 w/10000 的概率定向 i->j，否则 j->i。
//   求 E[#SCC] * 10000^{n(n-1)} mod 998244353。
//   记 Edeg = n(n-1)/2。
//   竞赛图的强连通分量缩点后是一条链，于是对任意点集 S，
//   “S 到补集的所有边都指向外” 当且仅当 S 是链上的一段前缀（含空集/全集），
//   故 #SCC = #{S : S 是前缀} - 1。
//   E[#SCC] = sum_{S} P(S 是前缀) - 1。而 P(S 是前缀) = prod_{被割边} (方向概率)
//   = 10000^{-|S|(n-|S|)} * prod_{被割边} 方向权重；故
//   答案 = 10000^{n(n-1)} * (T - 1)，
//   其中 T = sum_{S} 2^{-|S|(n-|S|)} * prod_{特殊边被割时} (该方向权重/5000)。
//   （每条被割边先统一记 5000 的概率 1/2，特殊边再把它换回真实权重 w 或 10000-w。）
//   特殊边只有 m<=19 条，其连通分量很小（点数 <= 边数+1 <= 20），
//   分量内暴力枚举 2^{点数}，得到按“选中点数”的多项式，再卷积；
//   剩下 r = n - 特殊点 个自由点只通过选中个数影响结果，用组合数求和。

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll MOD = 998244353LL;

static ll pw(ll b, ll e) {
    b %= MOD;
    if (b < 0) b += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}
static ll inv(ll a) { return pw(a, MOD - 2); }

static int par[64];
static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}
static void uni(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) par[a] = b;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // 读入特殊边（0-indexed 保留 u<v），扣除 5000 的“基准”
    static int eu[64], ev[64], ew[64];
    for (int i = 0; i < m; i++) {
        int u, v, w;
        if (scanf("%d %d %d", &u, &v, &w) != 3) return 0;
        eu[i] = u - 1; ev[i] = v - 1; ew[i] = w;
    }

    const ll inv5000 = inv(5000LL);

    // 并查集找特殊点连通分量
    for (int i = 0; i < n; i++) par[i] = i;
    for (int i = 0; i < m; i++) uni(eu[i], ev[i]);

    static int compId[64];
    for (int i = 0; i < n; i++) compId[i] = -1;

    // 收集分量
    std::vector<std::vector<int> > comps;     // 分量内点集
    std::vector<int> rootIdx(n, -1);
    for (int i = 0; i < n; i++) rootIdx[i] = -1;
    for (int i = 0; i < m; i++) {
        int r = find(eu[i]);
        if (rootIdx[r] < 0) {
            rootIdx[r] = (int)comps.size();
            comps.push_back(std::vector<int>());
        }
    }
    for (int v = 0; v < n; v++) {
        int rt = find(v);
        if (rootIdx[rt] >= 0) comps[rootIdx[rt]].push_back(v);
    }
    for (size_t c = 0; c < comps.size(); c++) std::sort(comps[c].begin(), comps[c].end());

    // 每个点在分量内是否被 tracked
    static bool isSpecial[64];
    for (int i = 0; i < n; i++) isSpecial[i] = false;
    for (size_t c = 0; c < comps.size(); c++)
        for (size_t j = 0; j < comps[c].size(); j++) isSpecial[comps[c][j]] = true;
    int k = 0;
    for (int i = 0; i < n; i++) if (isSpecial[i]) k++;

    // 每个点在它分量内的局部编号
    static int locId[64];
    for (int i = 0; i < n; i++) locId[i] = -1;
    for (size_t c = 0; c < comps.size(); c++)
        for (size_t j = 0; j < comps[c].size(); j++) locId[comps[c][j]] = (int)j;

    // 多项式 G[t] = 特殊点选中 t 个的权重和
    std::vector<ll> G(1, 1LL);
    for (size_t c = 0; c < comps.size(); c++) {
        int vs = (int)comps[c].size();
        std::vector<ll> cnt(vs + 1, 0);
        // 该分量内的边
        std::vector<int> inside;
        for (int i = 0; i < m; i++)
            if (find(eu[i]) == find(comps[c][0])) inside.push_back(i);
        int total = 1 << vs;
        for (int mask = 0; mask < total; mask++) {
            ll wgt = 1;
            bool dead = false;
            for (size_t t = 0; t < inside.size(); t++) {
                int id = inside[t];
                int a = locId[eu[id]], b = locId[ev[id]];
                bool inS_a = (mask >> a) & 1;
                bool inS_b = (mask >> b) & 1;
                if (inS_a == inS_b) continue;       // 未被割，因子 1
                int realw = ew[id];
                ll f;
                if (inS_a) f = (ll)realw * inv5000 % MOD;            // a<b，正向 a->b
                else f = (ll)(10000 - realw) * inv5000 % MOD;        // 反向 b->a
                if (f == 0) { dead = true; break; }
                wgt = wgt * f % MOD;
            }
            if (dead) continue;
            int pc = __builtin_popcount((unsigned)mask);
            cnt[pc] = (cnt[pc] + wgt) % MOD;
        }
        std::vector<ll> ng(G.size() + vs, 0);
        for (size_t i = 0; i < G.size(); i++) {
            if (!G[i]) continue;
            for (int j = 0; j <= vs; j++) {
                if (!cnt[j]) continue;
                ng[i + j] = (ng[i + j] + G[i] * cnt[j]) % MOD;
            }
        }
        G.swap(ng);
    }

    int r = n - k;                         // 自由点数

    // 组合数 C(r, t)
    std::vector<ll> fac(r + 1), ifac(r + 1);
    fac[0] = 1;
    for (int i = 1; i <= r; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[r] = inv(fac[r]);
    for (int i = r; i >= 1; i--) ifac[i - 1] = ifac[i] * i % MOD;
    std::vector<ll> comb(r + 1, 0);
    for (int t = 0; t <= r; t++) comb[t] = fac[r] * ifac[t] % MOD * ifac[r - t] % MOD;

    // (1/2) 的幂，最大指数 n^2/4
    const ll inv2 = inv(2LL);
    int maxExp = n * n / 4 + 2;
    std::vector<ll> p5000(maxExp + 1, 1);
    for (int i = 1; i <= maxExp; i++) p5000[i] = p5000[i - 1] * inv2 % MOD;

    // T = sum_{S} 5000^{t(n-t)} prod 特殊边因子
    ll T = 0;
    for (size_t ts = 0; ts < G.size(); ts++) {
        if (!G[ts]) continue;
        ll sub = 0;
        for (int tf = 0; tf <= r; tf++) {
            if (!comb[tf]) continue;
            int t = (int)ts + tf;
            int e = t * (n - t);
            sub = (sub + comb[tf] * p5000[e]) % MOD;
        }
        T = (T + G[ts] * sub) % MOD;
    }

    ll ans = pw(10000, (ll)n * (n - 1)) % MOD * ((T - 1) % MOD + MOD) % MOD;
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
