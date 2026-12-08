// UOJ #279 【UTR #2】题目交流通道
// 计数：完全图边权 w(i,j) in [0,k]，使最短路矩阵恰为 d。答案 mod 998244353，无解输出 0。
//
// ---- 模型（推导见 uoj-279.md） ----
// 直接边给 w(i,j)<=k，故必有 d(i,j)<=k；且任何路径 sum w >= sum d >= d(i,j)（三角不等式），
// 所以 w>=d 时 APSP(w)>=d 恒成立。要恰等号，每个点对需"紧路径"：每条边取 w=d(i,j) 且
// 沿路 d 值和恰为 d(i,j)。于是问题等价于：把"紧边"集合 H 选出（H 内边权强制 = d），
// 其余边各自有 (k-d) 种取法，要求 dist_H = d。
//
// 1) 必要条件：d(i,i)=0、d 对称、d<=k、三角不等式。任一不满足 => 0。
// 2) d=0 的点归为一类（三角不等式保证传递）。同一类内 d=0 要求全 0 路径，即类内 0 权边
//    必须连通；类内非 0 边不影响任何距离。故每类贡献 g(s)（类内 0 权边连通生成图数）：
//      T(s)=(k+1)^{C(s,2)} = sum_{t=1..s} C(s-1,t-1) g(t) k^{t(s-t)} (k+1)^{C(s-t,2)}
//    枚举 1 号点所在 0-连通块大小 t，跨块边必须非 0。
// 3) 跨类块 (I,J)，D=D(I,J)>0，s=|I|, t=|J|，块内 s*t 个点对都取 D..k。
//    - 若存在"真正的中间类"K（0 < D(I,K) < D 且 D(I,K)+D(K,J)=D）：取最小层的 K，
//      可证块 (I,K) 在任意合法方案里必有一条紧边（否则它自身无低层见证），
//      而类内 0 权连通 => I 内任意点经全 0 路到该紧边端点 => 块 (I,J) 每个点对都有低层见证。
//      于是块内点对各自自由 => (k-D+1)^{s*t}。
//    - 否则块内必须至少有一条紧边（否则无任何见证）=> (k-D+1)^{s*t} - (k-D)^{s*t}。
//    注意 s=t=1 时两种情形都恰为 1（强制紧），与样例一致。
// 4) 上述各因子互相独立 => 答案 = g 的连乘 × 各跨类块因子。
// 复杂度 O(n^3)，n=400 约 6.4e7 次比较。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
const ll MOD = 998244353;

static int n;
static ll K;

static ll modpow(ll a, ll e) {
    a %= MOD;
    if (a < 0) a += MOD;
    ll r = 1 % MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

static ll C[405][405];
static ll gVal[405];
static ll pwK[405 * 405];
static ll pwK1[405 * 405];

static int ufFind(std::vector<int>& p, int x) {
    while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
    return x;
}

int main() {
    if (scanf("%d %lld", &n, &K) != 2) { printf("0\n"); return 0; }
    if (n < 1 || n > 400) { return 0; }

    std::vector<std::vector<ll> > d(n, std::vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%lld", &d[i][j]) != 1) { printf("0\n"); return 0; }

    // ---- 必要条件 ----
    for (int i = 0; i < n; i++) {
        if (d[i][i] != 0) { printf("0\n"); return 0; }
        for (int j = 0; j < n; j++) {
            if (d[i][j] != d[j][i]) { printf("0\n"); return 0; }
            if (d[i][j] < 0 || d[i][j] > K) { printf("0\n"); return 0; }
        }
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            ll dij = d[i][j];
            for (int t = 0; t < n; t++)
                if (d[i][t] + d[t][j] < dij) { printf("0\n"); return 0; }
        }

    // ---- d=0 分类 ----
    std::vector<int> par(n);
    for (int i = 0; i < n; i++) par[i] = i;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (d[i][j] == 0) {
                int a = ufFind(par, i), b = ufFind(par, j);
                if (a != b) par[a] = b;
            }
    std::vector<int> rep;          // 每类代表点
    std::vector<int> clsOf(n, -1);
    for (int i = 0; i < n; i++) {
        int r = ufFind(par, i);
        if (clsOf[r] < 0) { clsOf[r] = (int)rep.size(); rep.push_back(r); }
        clsOf[i] = clsOf[r];
    }
    int nc = (int)rep.size();
    std::vector<int> sz(nc, 0);
    for (int i = 0; i < n; i++) sz[clsOf[i]]++;

    // ---- 幂表 ----
    int maxE = n * n + n + 5;
    pwK[0] = 1 % MOD; pwK1[0] = 1 % MOD;
    ll kk = K % MOD, k1 = (K + 1) % MOD;
    for (int e = 1; e < maxE; e++) {
        pwK[e] = pwK[e - 1] * kk % MOD;
        pwK1[e] = pwK1[e - 1] * k1 % MOD;
    }
    for (int s = 0; s <= n; s++) {
        C[s][0] = 1 % MOD;
        for (int t = 1; t <= s; t++) {
            ll up = (t <= s - 1) ? C[s - 1][t] : 0;
            C[s][t] = (C[s - 1][t - 1] + up) % MOD;
        }
    }

    // ---- 类内 0-连通 计数 g(s) ----
    gVal[1] = 1 % MOD;
    for (int s = 2; s <= n; s++) {
        ll tot = pwK1[s * (s - 1) / 2];
        for (int t = 1; t < s; t++) {
            ll ways = C[s - 1][t - 1] * gVal[t] % MOD;
            ways = ways * pwK[t * (s - t)] % MOD;
            ways = ways * pwK1[(s - t) * (s - t - 1) / 2] % MOD;
            tot -= ways;
            if (tot < 0 || tot >= MOD) tot %= MOD;
        }
        gVal[s] = (tot % MOD + MOD) % MOD;
    }

    ll ans = 1 % MOD;
    for (int c = 0; c < nc; c++) if (sz[c] > 1) ans = ans * gVal[sz[c]] % MOD;

    // ---- 跨类块 ----
    for (int a = 0; a < nc; a++) {
        for (int b = a + 1; b < nc; b++) {
            ll D = d[rep[a]][rep[b]];
            if (D <= 0) continue;
            ll e = (ll)sz[a] * (ll)sz[b];
            bool mid = false;
            for (int c = 0; c < nc; c++) {
                if (c == a || c == b) continue;
                ll x = d[rep[a]][rep[c]];
                if (x <= 0 || x >= D) continue;
                if (x + d[rep[c]][rep[b]] == D) { mid = true; break; }
            }
            ll total = modpow(K - D + 1, e);
            if (!mid) {
                ll none = modpow(K - D, e);
                total = (total - none) % MOD;
                if (total < 0) total += MOD;
            }
            ans = ans * total % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
