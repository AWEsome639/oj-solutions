/* =============================================================================
 * LibreOJ #10070  「一本通 3.1 练习 5」最小生成树计数        (原题: JSOI 2008)
 * -----------------------------------------------------------------------------
 * 约束: 1<=n<=100, 1<=m<=1000, 1<=c<=1e9; 无自环、无重边; 同权值的边 <= 10 条。
 * 答案对 31011 取模 (31011 = 3 × 10337, 非素数)。
 *
 * 做法: Kruskal 按边权分组, 每组把 G_{<w} 的连通块收缩, 收缩图上用 Matrix-Tree
 *       定理数"该组能取多少种边集"; 各组选法数相乘。
 *       模数非素数 => 拆成 mod 3 与 mod 10337 两个素域分别高斯消元, 再 CRT 合回。
 * 复杂度: O(m log m) + Σ_w O(k_w^3), 其中 k_w 是该权值组收缩后的点数。
 *         由"同权边 <= 10"知 k_w <= 21, 故总代价极小(实测最坏 < 5 ms)。
 *
 * -----------------------------------------------------------------------------
 * 【推导 1】为什么各权值组可以独立相乘 —— 先证"块结构由前缀唯一决定"
 *
 * 记号: E_{<=w} = {e : w(e) <= w}, G_{<=w} = (V, E_{<=w}), c(H) = H 的连通块数。
 *
 * 引理 1: 对任一 MST T 与任一 w, T ∩ E_{<=w} 的连通块 == G_{<=w} 的连通块。
 *   证 (⊇, 即 G_{<=w} 里连通的点在 T∩E_{<=w} 里也连通):
 *     反设存在 e∈E_{<=w}, 其两端 u,v 在 T∩E_{<=w} 中不连通。
 *     T 中 u→v 的唯一路径 P 上必有边 f 满足 w(f) > w:
 *       否则 P 上每条边权都 <= w, 则 P ⊆ T∩E_{<=w}, u,v 就连通了, 矛盾。
 *     于是 T - f + e 仍是生成树(换边不断开), 且权严格减少 w(f)-w(e) > 0,
 *     与 T 最小矛盾。故两端必连通。
 *   证 (⊆): T∩E_{<=w} 的边全在 G_{<=w} 里, 所以它的每个连通块都被 G_{<=w}
 *     的某个连通块包含, 即它是 G_{<=w} 块划分的"加细"。
 *   两个方向合起来: c(T∩E_{<=w}) = c(G_{<=w})。  ∎
 *
 * 推论 1: 任一 MST 取权为 w 的边数恒为 c(G_{<w}) - c(G_{<=w}), 与具体 MST 无关
 *         (对 G_{<w} 用引理 1 得 c(T∩E_{<w}) = c(G_{<w}), 而
 *          T∩E_{<=w} = (T∩E_{<w}) ∪ (T∩E_w), 且后者这条边集在每个块内部无环,
 *          故 c(T∩E_{<=w}) = c(G_{<w}) - |T∩E_w|)。
 *         于是"每个权值组选几条边"是常数, 组与组之间的选择互不约束 => 相乘。
 *
 * 【推导 2】每一组到底有多少种选法 —— 收缩图上的生成树, 且是双射
 *
 * 把 G_{<w} 的每个连通块收缩成一个点, 得到(多重)图 H_w:
 *   H_w 的点集 = G_{<w} 的连通块;  H_w 的边集 = E_w
 *   (若 e∈E_w 的两端已在同一块内, 它在 H_w 中是自环, 永远不能选)。
 * 记 C_w = G_{<=w} 的连通块集合(它就是 H_w 的连通块集合, 外加孤立点)。
 *
 * 命题: {T ∩ E_w : T 是原图的 MST} ≅ Π_{K∈C_w} (H_w[K] 的生成树全体)。
 *   证 (→): 引理 1 给出 T∩E_{<=w} 的块 == C_w。
 *        固定 K∈C_w。T 在 K 内部把 K 的收缩点连成一张连通图(因为 K 是
 *        T∩E_{<=w} 的一个块), 又 T 无环 => 这部分是 H_w[K] 的生成树。
 *        注意 T∩E_w 不跨 K: 跨 K 就等于跨 C_w 的块, 与引理 1 矛盾。
 *   证 (←): 反过来, 对每个 w、每个 K∈C_w 各取一棵 H_w[K] 的生成树, 全取出来
 *        得到边集 T。条数 = Σ_w (c(G_{<w}) - c(G_{<=w})) = c(G_∅) - c(G_all)
 *        = n - 1 (图连通时; 望远镜求和)。
 *        无环性: 每组内部, 所选边在 H_w 的每个块里是树, 且收缩点来自不同的
 *        G_{<w} 块, 所以加上更小的边也不会成环 => T 是生成树。
 *        n-1 条边 + 无环 + 连通 => 生成树; 其权 = Σ_w w·(推论 1 的常数) = 任一
 *        MST 的权 => T 是 MST。
 *    两个映射互逆(从 T 取出各组边, 再拼回去就是 T), 故为双射 => 选法数相乘。∎
 *
 * 落脚: 答案 = Π_w Π_{K∈C_w} τ(H_w[K])  mod 31011, 其中 τ = 生成树棵数。
 * 实现时不需要真的建 C_w: 对每组边收缩后作并查集, 同一并查集块就是一个 K。
 *
 * 【推导 3】Matrix-Tree 定理(Cauchy–Binet 版, 自己推; 带重边)
 *
 * 设 H 是 n 点无向多重图, m_ij = i,j 之间的边数(自环丢弃)。
 * 拉普拉斯矩阵 L: L_ii = Σ_j m_ij (按边数个算度), L_ij = -m_ij (i≠j)。
 * 结论: τ(H) = L 的任一 (n-1) 阶主子式((n-1)×(n-1), 删同一行同一列)的行列式。
 *
 * 证: 取 n×m 的定向关联矩阵 B, B_{v,e} = +1 (v 是 e 的起点), -1 (终点), 0。
 *   则 (B B^T)_{ij} = Σ_e B_{ie}B_{je} = (i=j ? deg(i) : -m_ij) = L_ij, 即 L = B B^T
 *   (重边自动累加, 这正是"按边集算不同"的口径)。
 *   删去第 n 行得 B' ((n-1)×m), 删去第 n 行第 n 列的 L' = B' (B')^T。
 *   由 Cauchy–Binet: det L' = Σ_{S⊆E, |S|=n-1} det(B'_S)^2  (B'_S 取 S 对应列)。
 *   只需证: det(B'_S)^2 = 1 (S 是生成树) / 0 (否则)。
 *     · S 含圈 C: 把 C 的边按同一方向写, Σ_{e∈C} ±(第 e 列) = 0 (每点一进一出),
 *       列线性相关 => det = 0。
 *     · S 是生成树: 以删掉的点 n 为根做"剥叶子"; 叶子点只有一条边在 S 中,
 *       故它那行恰有一个 ±1; 依次把叶子边排到当前最后一列、叶子行排到最后一行,
 *       得到三角阵, 对角元全 ±1 => det = ±1。
 *   故 det L' = Σ_S [S 是生成树] = τ(H)。  ∎
 *   实现: 只需 L 的 (n-1)×(n-1) 主子式, 复杂度 O(n^3)。
 *
 * 【推导 4】模数 31011 非素数 => 必须 CRT, 不能直接高斯消元
 *
 * 31011 = 3 × 10337。检验 10337 是素数: 用 <= sqrt(10337)≈101.7 的所有素数
 *   (2,3,5,...,101) 试除皆不整除, 故 10337 为素数。
 * 高斯消元需要"除以主元", 模 31011 时若主元与 31011 不互素(例如主元 ≡ 3、
 *   ≡ 10337 或 = 0), 逆元不存在, 常规做法直接崩(本题很多 AC 代码用"同权边<=10"
 *   爆搜绕开, 这里用更通用的路线)。
 * 取两个素数 p1 = 3, p2 = 10337。τ mod p 在 GF(p) 里用费马小定理求逆(Fermat:
 *   用 p 是素数), 消元完全合法。然后 CRT 合成:
 *       x ≡ r3 (mod 3),  x ≡ r2 (mod 10337)
 *       x = r3 + 3t,  3t ≡ r2 - r3 (mod 10337) => t = (r2-r3)·inv3 mod 10337
 *       inv3 = 3446, 因为 3·3446 = 10338 ≡ 1 (mod 10337)。
 *       x = (r3 + 3t) mod 31011, 即 0..31010 内的唯一解 = τ mod 31011。
 * 没有 clamp、没有浮点、没有"取到边界就截断"。
 *
 * 【边界】不连通(含 n>1 且森林不全连通) => 不存在生成树, 按题意输出 0;
 *         n == 1 时 0 条边即一棵树, 输出 1。
 * 【溢出】边权用 long long 存; 消元中 f*a[i][c] < 10337^2 ≈ 1.07e8, 全用 long long;
 *         没有对 int 做移位(题目也用不到 <<)。
 * ============================================================================= */

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 31011; /* = 3 * 10337 */
static const int P1  = 3;
static const int P2  = 10337;
static const int INV3 = 3446; /* 3 * 3446 = 10338 ≡ 1 (mod 10337) */

/* ---------- 并查集(按秩合并 + 路径压缩) ---------- */
struct DSU {
    vector<int> fa, rk;
    explicit DSU(int n = 0) : fa(n), rk(n, 0) {
        for (int i = 0; i < n; ++i) fa[i] = i;
    }
    int find(int x) {
        while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rk[a] < rk[b]) swap(a, b);
        fa[b] = a;
        if (rk[a] == rk[b]) ++rk[a];
        return true;
    }
};

static long long powMod(long long b, long long e, long long p) {
    long long r = 1 % p;
    b %= p;
    while (e > 0) {
        if (e & 1LL) r = r * b % p;
        b = b * b % p;
        e >>= 1;
    }
    return r;
}

/* 求 det(A) mod p, p 为素数(用 GF(p) 里的域除法, 费马小定理求逆) */
static long long detModPrime(vector<vector<long long> > a, long long p) {
    int n = (int)a.size();
    if (n == 0) return 1 % p;          /* 空矩阵行列式 = 1 (单点块的生成树数) */
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            a[i][j] %= p;
            if (a[i][j] < 0) a[i][j] += p;
        }
    long long det = 1 % p;
    for (int col = 0; col < n; ++col) {
        int piv = -1;
        for (int r = col; r < n; ++r)
            if (a[r][col] != 0) { piv = r; break; }
        if (piv < 0) return 0;                      /* 整列全 0 => det = 0 */
        if (piv != col) {
            swap(a[piv], a[col]);
            det = (p - det) % p;                    /* 换行 => det 变号 */
        }
        long long inv = powMod(a[col][col], p - 2, p); /* p 素数 => 费马小定理 */
        det = det * a[col][col] % p;
        for (int r = col + 1; r < n; ++r) {
            if (a[r][col] == 0) continue;
            long long f = a[r][col] * inv % p;
            for (int c = col; c < n; ++c) {
                a[r][c] = (a[r][c] - f * a[col][c]) % p;
                if (a[r][c] < 0) a[r][c] += p;
            }
        }
    }
    return det % p;
}

/* 用 CRT 把 (det mod 3, det mod 10337) 合成为 det mod 31011 */
static long long detMod31011(const vector<vector<long long> > &a) {
    long long r3 = detModPrime(a, P1);
    long long r2 = detModPrime(a, P2);
    long long d = ((r2 - r3) % P2 + P2) % P2;
    long long t = d * INV3 % P2;
    long long x = (r3 + 3LL * t) % MOD;             /* 唯一解, 落在 [0, MOD) */
    return x;
}

struct Edge {
    int a, b;
    long long w;
};

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<Edge> es(m);
    for (int i = 0; i < m; ++i) {
        long long a = 0, b = 0, c = 0;
        if (scanf("%lld %lld %lld", &a, &b, &c) != 3) return 0;
        /* 题面节点编号 1..n, 内部统一转成 0..n-1 */
        es[i].a = (int)a - 1; es[i].b = (int)b - 1; es[i].w = c;
    }
    sort(es.begin(), es.end(),
         [](const Edge &x, const Edge &y) { return x.w < y.w; });

    DSU dsu(n);
    vector<int> idx(n, -1);      /* 原图连通块根 -> H_w 里的局部编号 */
    long long ans = 1 % MOD;

    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && es[j].w == es[i].w) ++j;   /* [i, j) 是同一权值组 */

        /* ---- 1. 收缩: G_{<w} 的每个块变成一个点, 收集 H_w 的边(去掉自环) ---- */
        vector<int> nodes;                          /* 局部编号 -> 原图块根 */
        vector<pair<int, int> > le;                 /* H_w 的边(局部编号) */
        for (int t = i; t < j; ++t) {
            int ra = dsu.find(es[t].a);
            int rb = dsu.find(es[t].b);
            if (ra == rb) continue;                 /* 已被更小的边连通 => 自环, 不可选 */
            if (idx[ra] < 0) { idx[ra] = (int)nodes.size(); nodes.push_back(ra); }
            if (idx[rb] < 0) { idx[rb] = (int)nodes.size(); nodes.push_back(rb); }
            le.push_back(make_pair(idx[ra], idx[rb]));
        }

        int k = (int)nodes.size();
        if (k > 0) {
            /* ---- 2. 拉普拉斯矩阵: 重边按条数累加(不合并, 保证"边集不同即不同") ---- */
            vector<vector<long long> > L(k, vector<long long>(k, 0));
            for (size_t e = 0; e < le.size(); ++e) {
                int u = le[e].first, v = le[e].second;
                if (u == v) continue;               /* 理论上不会出现, 保险 */
                L[u][u] += 1; L[v][v] += 1;
                L[u][v] -= 1; L[v][u] -= 1;
            }

            /* ---- 3. 按 H_w 的连通块(K ∈ C_w)分块, 每块求生成树数, 乘起来 ---- */
            DSU h(k);
            for (size_t e = 0; e < le.size(); ++e) h.unite(le[e].first, le[e].second);
            vector<int> cid(k, -1), rootToC(k, -1);
            int nc = 0;
            for (int x = 0; x < k; ++x) {
                int r = h.find(x);
                if (rootToC[r] < 0) rootToC[r] = nc++;
                cid[x] = rootToC[r];
            }
            vector<vector<int> > comp(nc);
            for (int x = 0; x < k; ++x) comp[cid[x]].push_back(x);

            long long ways = 1 % MOD;
            for (int c = 0; c < nc; ++c) {
                int sz = (int)comp[c].size();
                if (sz <= 1) continue;              /* 孤立点: 1 种(什么都不选) */
                int s = sz - 1;
                vector<vector<long long> > mat(s, vector<long long>(s, 0));
                for (int r = 0; r < s; ++r)
                    for (int q = 0; q < s; ++q)
                        mat[r][q] = L[comp[c][r]][comp[c][q]];
                long long trees = detMod31011(mat); /* 该块生成树数 mod 31011 */
                ways = ways * trees % MOD;
            }
            ans = ans * ways % MOD;
        }

        /* ---- 4. 把本组边并入并查集 => 得到 G_{<=w} 的块划分 ---- */
        for (int t = i; t < j; ++t) dsu.unite(es[t].a, es[t].b);
        for (size_t t = 0; t < nodes.size(); ++t) idx[nodes[t]] = -1; /* 复位 */
        i = j;
    }

    /* ---- 5. 连通性: 不连通则无生成树 => 0 ---- */
    int blocks = 0;
    for (int v = 0; v < n; ++v)
        if (dsu.find(v) == v) ++blocks;
    if (blocks != 1) { printf("0\n"); return 0; }

    printf("%lld\n", ans % MOD);
    return 0;
}
