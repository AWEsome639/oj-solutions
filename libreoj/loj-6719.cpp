// LOJ #6719 「300iq Contest 2」数仙人掌 加强版
// 统计 n<=18 的简单图中，边集子图是仙人掌（连通、每条边至多属于一个简单环）的方案数 mod 998244353
//
// 算法：
//   1) 环的集合幂级数 Z：Z[S] = S 上的简单环个数（|S|=2 时一条边也算 2-环）。
//      按 mask 的最小点做起点，O(2^n n^2) 的哈密顿路径 DP 得到，方向重复用 1/2 除掉。
//   2) 仙人掌 = 若干环在公共点上"套"起来的树状结构。按顶点 i 从小到大做牛顿迭代：
//      设当前 F = 所有"环的交点都 < i"的仙人掌。把 F 里所有含 i 的项挖掉 i 得到 G，
//      做集合幂级数 exp（无序粘在 i 上），再把 i 塞回去，多出来的项就是"最大交点为 i"的仙人掌。
//      exp 用最小值位递推：E[T] = sum_{P 包含 min(T), P<=T} G[P] E[T\P]。
//   3) 答案 F[V]（n=1 特判为 1）。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int INV2 = (MOD + 1) / 2;

int n, m, full;
int adjm[18];

static int cycSPS[1 << 18];       // Z[S]
static int f[1 << 18];            // 当前仙人掌 SPS
static int g[1 << 18];            // delete_i(F)
static int e[1 << 18];            // exp(g)
static int hdp[1 << 18][18];      // 哈密顿路径计数 (起点 = mask 的最低位)

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        adjm[u] |= 1 << v;
        adjm[v] |= 1 << u;
    }
    if (n == 1) { puts("1"); return 0; }
    full = (1 << n) - 1;

    /* ---------- 1. 环的集合幂级数 ---------- */
    for (int mask = 1; mask <= full; mask++) {
        int b = __builtin_ctz((unsigned)mask);
        int bbit = 1 << b;
        if (mask == bbit) { hdp[mask][b] = 1; continue; }
        int pm0 = mask ^ bbit;
        int vv = pm0;
        while (vv) {
            int lbv = vv & (-vv), v = __builtin_ctz((unsigned)lbv);
            vv ^= lbv;
            int pm = mask ^ lbv;
            int s = 0, cand = adjm[v] & pm;
            while (cand) {
                int lbu = cand & (-cand), u = __builtin_ctz((unsigned)lbu);
                cand ^= lbu;
                s += hdp[pm][u];
                if (s >= MOD) s -= MOD;
            }
            hdp[mask][v] = s;
        }
        if ((pm0 & (pm0 - 1)) == 0) {          // |S| == 2 : 一条边即一个 2-环
            int v = __builtin_ctz((unsigned)pm0);
            cycSPS[mask] = ((adjm[b] >> v) & 1) ? 1 : 0;
        } else {                                // |S| >= 3 : 哈密顿回路数 / 2
            long long s = 0;
            int cand = adjm[b] & mask;
            while (cand) {
                int lbu = cand & (-cand), u = __builtin_ctz((unsigned)lbu);
                cand ^= lbu;
                s += hdp[mask][u];
            }
            cycSPS[mask] = (int)(s % MOD) * (long long)INV2 % MOD;
        }
    }

    /* ---------- 2. 逐点牛顿迭代 ---------- */
    memcpy(f, cycSPS, sizeof(int) * (size_t)(full + 1));
    for (int i = 0; i < n; i++) {
        int bit = 1 << i;
        for (int T = 0; T <= full; T++) {
            if (T & bit) continue;
            g[T] = f[T | bit];
        }
        e[0] = 1;
        for (int T = 1; T <= full; T++) {
            if (T & bit) continue;
            int lb = T & (-T), rest = T ^ lb;
            long long s = 0;
            int Q = rest;
            for (;;) {
                int P = Q | lb;
                s += (long long)g[P] * e[T ^ P] % MOD;
                if (Q == 0) break;
                Q = (Q - 1) & rest;
            }
            e[T] = (int)(s % MOD);
        }
        // F_new[T|i] = F_old[T|i] + (exp(G) - 1 - G)[T] = e[T]
        for (int T = 1; T <= full; T++) {
            if (T & bit) continue;
            f[T | bit] = e[T];
        }
    }
    printf("%d\n", f[full]);
    return 0;
}
