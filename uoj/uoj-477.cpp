// UOJ #477 【CTS2019】氪金手游
//
// 模型：
//   抽卡直到集齐所有卡，"首次出现的先后顺序" 与速率为 W_i 的独立指数变量
//   E_i 的先后顺序同分布（Plackett-Luce），且 P(T_u<T_v) = W_u/(W_u+W_v)。
//   N-1 条限制 "对任意非空真子集有边跨过" 等价于无向图连通 => 这些限制构成一棵树。
//   于是所求 = P(对所有树边 u->v 有 E_u < E_v)，再对 W_i 的分布（W_i 取 1/2/3）求期望。
//
// 树上求概率：
//   对子树 v 定义 U_v(t) = P(子树 v 内所有限制成立 且 E_v > t)，写成
//       U_v(t) = sum_s coef_v[s] * e^{-s t}       (s 为子树权值和的可能取值)
//   记 M_v = U_v(0) = P(子树 v 内限制全成立)。给定 E_v = x，各儿子独立：
//       边 v->c (E_v<E_c) 用 U_c(x)；边 c->v (E_c<E_v) 用 M_c - U_c(x)。
//   再乘 E_v 的密度 w_v e^{-w_v x} 并从 x=t 到无穷积分：
//       U_v(t) = sum_s coef_c[s] * w_v/(w_v+s) * e^{-(w_v+s) t}
//   答案 = M_root = sum_s coef_root[s]。W_i <= 3 => 背包容量 <= 3N。
//
// 复杂度 O(N * (3N)^2) 的上界可收紧为树形背包的 O((3N)^2/2)，N=1000 时约 4.5e6 次乘法。

#include <cstdio>
#include <vector>

static const int MOD = 998244353;
static const int MAXN = 1005;

static int N;
static int a[MAXN][3];
static int prob[MAXN][3];            // p_{i,j} = a_{i,j} / (a_{i,1}+a_{i,2}+a_{i,3})
static int invt[3 * MAXN + 16];      // 1..3N 的模逆元

static std::vector<int> dp[MAXN];    // dp[v][s] = coef_v[s]
static int mass[MAXN];               // M_v = U_v(0)

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], dir[2 * MAXN], ec;
static int par[MAXN], pdir[MAXN], order[MAXN];

static int mul_mod(int x, int y) {
    return (int)((long long)x * y % MOD);
}

static int pow_mod(int b, int e) {
    long long r = 1, x = b;
    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}

static void add_edge(int u, int v, int d) {
    to[ec] = v; dir[ec] = d; nxt[ec] = head[u]; head[u] = ec++;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < 3; j++)
            if (scanf("%d", &a[i][j]) != 1) return 0;

    for (int i = 0; i < N; i++) {
        long long sum = (long long)a[i][0] + a[i][1] + a[i][2];
        if (sum == 0) { prob[i][0] = prob[i][1] = prob[i][2] = 0; continue; }
        int invs = pow_mod((int)(sum % MOD), MOD - 2);
        for (int j = 0; j < 3; j++)
            prob[i][j] = mul_mod(a[i][j] % MOD, invs);
    }

    int lim = 3 * N + 8;
    invt[1] = 1;
    for (int i = 2; i <= lim; i++)
        invt[i] = (int)((long long)(MOD - MOD / i) * invt[MOD % i] % MOD);

    for (int i = 0; i <= N; i++) head[i] = -1;
    for (int i = 0; i + 1 < N; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        u--; v--;                 // 限制 (u,v)：E_u < E_v
        add_edge(u, v, 1);
        add_edge(v, u, 0);
    }

    // 以 0 号结点为根，迭代求 BFS 序（避免深递归）
    int cnt = 0;
    par[0] = -1; pdir[0] = 0; order[cnt++] = 0;
    for (int qi = 0; qi < cnt; qi++) {
        int v = order[qi];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == par[v]) continue;
            par[u] = v; pdir[u] = dir[e]; order[cnt++] = u;
        }
    }

    for (int oi = N - 1; oi >= 0; oi--) {
        int v = order[oi];
        std::vector<int> G(1, 1);        // 儿子们贡献的 f 之卷积
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int c = to[e];
            if (par[c] != v) continue;
            const std::vector<int> &dc = dp[c];
            std::vector<int> f(dc.size(), 0);
            if (dir[e] == 1) {           // v->c ：取 U_c(x)
                for (size_t s = 0; s < dc.size(); s++) f[s] = dc[s];
            } else {                     // c->v ：取 M_c - U_c(x)
                f[0] = mass[c];
                for (size_t s = 1; s < dc.size(); s++)
                    f[s] = dc[s] ? MOD - dc[s] : 0;
            }
            std::vector<int> H(G.size() + f.size() - 1, 0);
            for (size_t i = 0; i < G.size(); i++) {
                if (!G[i]) continue;
                long long gi = G[i];
                for (size_t j = 0; j < f.size(); j++) {
                    if (!f[j]) continue;
                    int &t = H[i + j];
                    t = (int)((t + gi * f[j]) % MOD);
                }
            }
            G.swap(H);
            std::vector<int>().swap(dp[c]);
        }

        int mx = (int)G.size() - 1;
        dp[v].assign(mx + 4, 0);
        for (int j = 1; j <= 3; j++) {          // 枚举 W_v = j
            int pj = prob[v][j - 1];
            if (!pj) continue;
            int pjj = mul_mod(pj, j);
            for (int s = 0; s <= mx; s++) {
                if (!G[s]) continue;
                int idx = j + s;                // idx <= 3N
                int coef = mul_mod(pjj, invt[idx]);
                dp[v][idx] = (int)((dp[v][idx] + (long long)G[s] * coef) % MOD);
            }
        }
        int last = 0;
        for (int s = (int)dp[v].size() - 1; s > 0; s--)
            if (dp[v][s]) { last = s; break; }
        dp[v].resize(last + 1);

        int m = 0;
        for (size_t s = 0; s < dp[v].size(); s++) m = (int)((m + dp[v][s]) % MOD);
        mass[v] = m;
    }

    printf("%d\n", mass[0]);
    return 0;
}
