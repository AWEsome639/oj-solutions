// UOJ #779 【NOIP2022】建造军营
// 提交形态：传统题（标准输入输出，非交互、非 SPJ、非 output-only）
// 做法：先缩 2-边连通分量（Tarjan 求桥），桥构成一棵树。
//   设选中的军营集合为 S（非空）。对任意一条边 e：
//     e 被看守 -> 图不变，连通性自动满足；
//     e 未被看守 -> 需要 S 在 G-e 中仍互相可达。
//   只有桥会破图，故必须看守的边集合 B(S) 恰为：桥树上"两侧都含 S"的边，
//   即 S 在桥树上的最小连通子树（Steiner 树）的边集。
//   于是方案数 = sum_{S!=empty} 2^{m-|B(S)|} = 2^m * sum_S (1/2)^{|B(S)|}。
//   树形 DP：w[v]=2^{cnt[v]}-1（该分量内非空选法），
//     T[v] = (1+w[v])*prod(1+T[u]/2) - 1        // 强制 v 在 Steiner 树内
//     U[v] = (1+w[v])*prod(1+T[u]/2) - 1 - sum T[u]/2 + sum U[u]
//   答案 = 2^m * U[root]。O(n+m)，无 log。
#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 500005;
const int MAXM = 1000005;
const int MOD = 1000000007;
const int INV2 = 500000004;

int n, m;
int eu[MAXM], ev[MAXM];
int head[MAXN], adj[2 * MAXM];

int dfn[MAXN], low[MAXN], pe[MAXN], itv[MAXN], stk[MAXN];
unsigned char isBridge[MAXM];

int dsu[MAXN], csz[MAXN], comp[MAXN], lab[MAXN];

int th[MAXN], tadj[2 * MAXN];

int par[MAXN], order[MAXN], wgt[MAXN], T[MAXN], U[MAXN];

static char ibuf[1 << 20];
static int blen = 0, bpos = 0;

inline int gc() {
    if (bpos == blen) {
        blen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[bpos++];
}

inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

inline int find(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}

} // namespace

int main() {
    n = readInt();
    m = readInt();
    if (n < 1) return 0;

    for (int i = 1; i <= n; ++i) { head[i] = 0; dsu[i] = i; }
    for (int i = 0; i < m; ++i) {
        int u = readInt(), v = readInt();
        eu[i] = u; ev[i] = v;
        ++head[u]; ++head[v];
    }
    // 前缀和 -> CSR
    {
        int s = 0;
        for (int i = 1; i <= n; ++i) { int d = head[i]; head[i] = s; s += d; }
        head[n + 1] = s;
        for (int i = 1; i <= n; ++i) itv[i] = head[i];
        for (int i = 0; i < m; ++i) {
            adj[itv[eu[i]]++] = i;
            adj[itv[ev[i]]++] = i;
        }
    }

    // Tarjan 求桥（迭代）
    memset(dfn, 0, sizeof(int) * (n + 2));
    memset(isBridge, 0, (size_t)m);
    int timer = 0;
    for (int r = 1; r <= n; ++r) {
        if (dfn[r]) continue;
        dfn[r] = low[r] = ++timer;
        pe[r] = -1; itv[r] = head[r];
        int sp = 0;
        stk[sp++] = r;
        while (sp > 0) {
            int v = stk[sp - 1];
            if (itv[v] < head[v + 1]) {
                int e = adj[itv[v]++];
                if (e == pe[v]) continue;
                int u = eu[e] ^ ev[e] ^ v;
                if (!dfn[u]) {
                    dfn[u] = low[u] = ++timer;
                    pe[u] = e; itv[u] = head[u];
                    stk[sp++] = u;
                } else if (dfn[u] < low[v]) {
                    low[v] = dfn[u];
                }
            } else {
                --sp;
                if (sp > 0) {
                    int p = stk[sp - 1];
                    if (low[v] < low[p]) low[p] = low[v];
                    if (low[v] > dfn[p]) isBridge[pe[v]] = 1;
                }
            }
        }
    }

    // 非桥边并查集缩点
    for (int i = 0; i < m; ++i) {
        if (isBridge[i]) continue;
        int a = find(eu[i]), b = find(ev[i]);
        if (a != b) dsu[a] = b;
    }
    memset(lab, 0, sizeof(int) * (n + 2));
    memset(csz, 0, sizeof(int) * (n + 2));
    int k = 0;
    for (int i = 1; i <= n; ++i) {
        int r = find(i);
        if (!lab[r]) lab[r] = ++k;
        comp[i] = lab[r];
    }
    for (int i = 1; i <= n; ++i) ++csz[comp[i]];

    // 桥树（CSR）
    {
        int s = 0;
        for (int i = 1; i <= k; ++i) th[i] = 0;
        for (int i = 0; i < m; ++i) {
            if (!isBridge[i]) continue;
            ++th[comp[eu[i]]]; ++th[comp[ev[i]]];
        }
        for (int i = 1; i <= k; ++i) { int d = th[i]; th[i] = s; s += d; }
        th[k + 1] = s;
        for (int i = 1; i <= k; ++i) itv[i] = th[i];
        for (int i = 0; i < m; ++i) {
            if (!isBridge[i]) continue;
            int a = comp[eu[i]], b = comp[ev[i]];
            tadj[itv[a]++] = b;
            tadj[itv[b]++] = a;
        }
    }

    // 2 的幂
    int lim = n + 1;
    int *pw = new int[lim + 1];
    pw[0] = 1;
    for (int i = 1; i <= lim; ++i) pw[i] = (int)((long long)pw[i - 1] * 2 % MOD);
    long long pw2m = 1;
    {
        long long base = 2, ex = m;
        while (ex > 0) {
            if (ex & 1) pw2m = pw2m * base % MOD;
            base = base * base % MOD;
            ex >>= 1;
        }
    }
    for (int i = 1; i <= k; ++i) {
        int c = csz[i];
        wgt[i] = (int)((pw[c] - 1 + MOD) % MOD);
    }

    // 迭代 DFS 定序（以分量 1 为根），逆序做 DP
    par[1] = 0;
    order[0] = 1;
    int cnt = 1;
    {
        int sp = 0;
        stk[sp++] = 1;
        while (sp > 0) {
            int v = stk[--sp];
            for (int i = th[v]; i < th[v + 1]; ++i) {
                int u = tadj[i];
                if (u == par[v]) continue;
                par[u] = v;
                order[cnt++] = u;
                stk[sp++] = u;
            }
        }
    }
    for (int idx = k - 1; idx >= 0; --idx) {
        int v = order[idx];
        long long prod = 1, sumT = 0, sumU = 0;
        for (int i = th[v]; i < th[v + 1]; ++i) {
            int u = tadj[i];
            if (u == par[v]) continue;
            long long tu = (long long)T[u] * INV2 % MOD;
            prod = prod * ((1 + tu) % MOD) % MOD;
            sumT += tu; if (sumT >= MOD) sumT -= MOD;
            sumU += U[u]; if (sumU >= MOD) sumU -= MOD;
        }
        long long P = (long long)(1 + wgt[v]) % MOD * prod % MOD;
        long long Tv = (P - 1 + MOD) % MOD;
        long long Uv = ((P - 1 - sumT + sumU) % MOD + MOD) % MOD;
        T[v] = (int)Tv;
        U[v] = (int)Uv;
    }

    long long ans = pw2m * (long long)U[1] % MOD;
    printf("%lld\n", ans);
    delete[] pw;
    return 0;
}
