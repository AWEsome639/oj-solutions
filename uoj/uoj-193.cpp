/*
 * UOJ #193 【UR #14】人类补完计划
 *
 * 题意：给定 n 点 m 边无向图。对边集子集 S_e，令 S_v 为被 S_e 中至少一条边相邻的点集。
 * S_e 好 <=> |S_e| = |S_v| 且 (S_v, S_e) 连通。权值 = 2^w，w = S_e 中度数 >= 2 的点数。
 * 求所有好边集权值和 mod 998244353。n <= 16。
 *
 * 好边集 <-> 连通的单圈生成子图（|E|=|V| 且连通 => 恰含一个环）。
 *
 * 解法（函数图技巧）：
 *   对每个点集 S 定义"函数图"：每个 v 选一个父亲 f(v) in N(v)∩S。
 *   连通函数图恰有一个环：
 *     - 环长 >= 3  <=> (单圈图 U, U 的环的两个方向) 之一，且 2^{|im f|} = 2^{#非叶子(U)}；
 *       故 环长>=3 的连通函数图权和 = 2 * Answer_S。
 *     - 环长 = 2 <=> (S 上的树, 树中一条被指定的边) 双射。
 *   于是 Answer_S = (C[S] - T2[S]) / 2，C 为连通函数图权和，T2 为含 2-环者。
 *
 *   C[S]：先算所有函数（可含 2-环/多分量）的权和
 *        A[S] = sum_{L subset S} (-1)^{|S|-|L|} 2^{|L|} prod_{v in S} |N(v) ∩ L|
 *     再按"最小点所在块"做指数公式反演得连通部分。
 *   T2[S]：= sum_{树 T} 2^{#非叶子(T)} * (|S|-1+L(T))，
 *          由 rooted-tree DP 得 X[S] = sum_T 2^{#非叶子}、Z[S] = sum_T #非叶子·2^{#非叶子}。
 */
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 16;
static const int MAXM = 1 << MAXN;

int n, m;
int nb[16];             /* nb[v] : 邻接位掩码 */
int pc[MAXM];
ll pw2[18], invs[18];

/* D[S][r]: 以 r 为根、点集恰为 S 的带权生成树：prod_v (2 if v 有儿子 else 1)
 * DZ[S][r]: 同上再乘上「非叶子点数」 */
static unsigned D[MAXM][16], DZ[MAXM][16];
/* F[X][r], G[X][r] (r not in X)：把 X 划分成若干块，每块指定一个邻接 r 的根 c，
 * 权重 prod D[B][c]；G 额外累加「X 中有儿子的点数」 */
static unsigned F[MAXM][16], G[MAXM][16];
/* ADJ[B][r] = sum_{c in B, c~r} D[B][c] */
static unsigned ADJ[MAXM][16], ADJK[MAXM][16];

static ll Aall[MAXM], C[MAXM], Xsum[MAXM], Zsum[MAXM];

int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    memset(nb, 0, sizeof(nb));
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        --a; --b;
        nb[a] |= 1 << b;
        nb[b] |= 1 << a;
    }
    int full = 1 << n;
    pc[0] = 0;
    for (int s = 1; s < full; s++) pc[s] = pc[s >> 1] + (s & 1);
    pw2[0] = 1;
    for (int i = 1; i < 18; i++) pw2[i] = pw2[i - 1] * 2 % MOD;
    for (int i = 1; i < 18; i++) invs[i] = (i == 1) ? 1 : (MOD - (MOD / i) * invs[MOD % i] % MOD);
    /* invs[2] 用于除以 2 */
    const ll inv2 = invs[2];

    /* ---------- 1. rooted tree DP: D, DZ ---------- */
    /* F[emptyset][r] = 1, G[emptyset][r] = 0 */
    for (int r = 0; r < n; r++) { F[0][r] = 1; G[0][r] = 0; }
    for (int k = 1; k <= n; k++) {
        /* (a) D, DZ for |S| = k */
        for (int S = 0; S < full; S++) {
            if (pc[S] != k) continue;
            for (int r = 0; r < n; r++) {
                if (!((S >> r) & 1)) continue;
                if (k == 1) { D[S][r] = 1; DZ[S][r] = 0; continue; }
                int X = S ^ (1 << r);
                ll f = F[X][r], g = G[X][r];
                D[S][r] = 2 * f % MOD;                     /* 根有儿子 => 因子 2 */
                DZ[S][r] = 2 * ((f + g) % MOD) % MOD;      /* (1+K)*2^{1+K}, K 的非根部分 */
            }
        }
        /* (b) ADJ[B][r] for |B| = k */
        for (int B = 0; B < full; B++) {
            if (pc[B] != k) continue;
            for (int r = 0; r < n; r++) {
                ll s = 0;
                int t = B & nb[r];
                ll s2 = 0;
                while (t) {
                    int c = __builtin_ctz(t);
                    t &= t - 1;
                    s += D[B][c];
                    s2 += DZ[B][c];
                }
                ADJ[B][r] = s % MOD;
                ADJK[B][r] = s2 % MOD;
            }
        }
        /* (c) F, G for |X| = k ：按最小元所在块划分 */
        for (int X = 0; X < full; X++) {
            if (pc[X] != k) continue;
            int low = X & (-X);
            int rest = X ^ low;
            for (int r = 0; r < n; r++) {
                if ((X >> r) & 1) continue;
                ll sf = 0, sg = 0;
                /* 枚举包含 low 的块 B ⊆ X */
                int sub = rest;
                while (1) {
                    int B = sub | low;
                    ll adj = ADJ[B][r], adjk = ADJK[B][r];
                    if (adj || adjk) {
                        int XB = X ^ B;
                        ll f2 = F[XB][r], g2 = G[XB][r];
                        sf += adj * f2 % MOD;
                        sg += (adjk * f2 + adj * g2) % MOD;
                    }
                    if (sub == 0) break;
                    sub = (sub - 1) & rest;
                }
                F[X][r] = sf % MOD;
                G[X][r] = sg % MOD;
            }
        }
    }

    /* ---------- 2. X[S] = sum_T 2^{#nonleaf}, Z[S] = sum_T #nonleaf * 2^{#nonleaf} ---------- */
    /* 无根树的正确权：根因子 = [儿子数 >= 2]，其余点 = [有儿子 >= 1] */
    for (int S = 1; S < full; S++) {
        int k = pc[S];
        ll sh = 0, sz = 0;
        int t = S;
        while (t) {
            int r = __builtin_ctz(t); t &= t - 1;
            if (k == 1) { sh += 1; continue; }
            int X = S ^ (1 << r);
            ll P0 = F[X][r], P1 = G[X][r];
            ll F1 = ADJ[X][r];
            ll G1 = ADJK[X][r];
            ll H  = (2 * P0 - F1) % MOD;
            ll HZ = (2 * (((P0 - F1 + P1 - G1) % MOD + MOD) % MOD) + G1) % MOD;
            sh += H; sz += HZ;
        }
        Xsum[S] = ((sh % MOD) + MOD) % MOD * invs[k] % MOD;
        Zsum[S] = ((sz % MOD) + MOD) % MOD * invs[k] % MOD;
    }

    /* ---------- 3. A[S]: 所有函数（可含 2-环、多分量）的权和 ---------- */
    for (int S = 0; S < full; S++) Aall[S] = 0;
    static int cntN[MAXN][MAXM];   /* cntN[v][L] = |N(v) ∩ L| */
    for (int v = 0; v < n; v++)
        for (int L = 0; L < full; L++) cntN[v][L] = pc[nb[v] & L];

    static ll h[MAXM];
    for (int L = 0; L < full; L++) {
        /* h[S] = prod_{v in S} |N(v) ∩ L|, 对 S ⊇ L ；按 S 递增顺序 */
        int comp = (full - 1) ^ L;
        int sub = 0;
        while (1) {
            int S = L | sub;
            if (S == L) {
                ll p = 1;
                int t = L;
                while (t) { int v = __builtin_ctz(t); t &= t - 1; p = p * cntN[v][L] % MOD; }
                h[S] = p;
            } else {
                int hi = 31 - __builtin_clz((unsigned)(S & ~L)); /* sub 最高位 */
                int v = hi;
                h[S] = h[S ^ (1 << v)] * cntN[v][L] % MOD;
            }
            Aall[S] = (Aall[S] + ((pc[S] - pc[L]) & 1 ? MOD - 1 : 1) * pw2[pc[L]] % MOD * h[S]) % MOD;
            if (sub == comp) break;
            sub = ((sub | ~comp) + 1) & comp;
        }
    }

    /* ---------- 4. 连通反演 C[S] ---------- */
    for (int k = 1; k <= n; k++) {
        for (int S = 0; S < full; S++) {
            if (pc[S] != k) continue;
            int low = S & (-S);
            ll val = Aall[S];
            int rest = S ^ low;
            int sub = rest;
            while (sub) {                       /* T = low|sub, T != S */
                int T = sub | low;
                val -= C[T] * Aall[S ^ T] % MOD;
                sub = (sub - 1) & rest;
            }
            C[S] = ((val % MOD) + MOD) % MOD;
        }
    }

    /* ---------- 5. T2[S] 与答案 ---------- */
    ll ans = 0;
    for (int S = 1; S < full; S++) {
        int k = pc[S];
        ll t2;
        if (k == 1) t2 = 0;
        else if (k == 2) {
            int a = __builtin_ctz(S), b = 31 - __builtin_clz((unsigned)S);
            t2 = ((nb[a] >> b) & 1) ? 4 : 0;
        } else {
            /* T2 = sum_T 2^{#nonleaf} (|S|-1+L), L = k - #nonleaf */
            ll x = Xsum[S], z = Zsum[S];
            /* sum_T 2^{N2} = x ; sum_T N2 * 2^{N2} = z ; L = k - N2
               T2 = (k-1)*x + sum_T L*2^{N2} = (k-1)*x + k*x - z */
            t2 = (((ll)(k - 1) * x + (ll)k * x - z) % MOD + MOD) % MOD;
        }
        ll u = ((C[S] - t2) % MOD + MOD) % MOD * inv2 % MOD;
        ans = (ans + u) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
