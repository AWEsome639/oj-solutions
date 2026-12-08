// UOJ #290 【ZJOI2017】仙人掌
// Count sets S of new edges (disjoint from E) s.t. G+S is a cactus.
//
// Key facts:
//  1. A new edge (u,v) is legal at all only if the u-v path uses bridges
//     exclusively: an existing cycle edge would then lie on two simple cycles.
//     (A u-v path that hits a cycle supernode must traverse cycle edges.)
//  2. Hence both endpoints lie in one component of the bridge forest (= all
//     bridges of G, which form a forest), and the "cycle" created is new edge +
//     the unique bridge path.  Such cycles are edge-disjoint iff the bridge
//     paths are, and no other simple cycle can appear (each edge of the cycle
//     space basis is in <= 1 simple cycle).  So the answer factorises over
//     bridge-forest components: count sets of pairwise edge-disjoint paths of
//     length >= 2 (length 1 would duplicate an existing bridge).
//  3. Tree DP on a rooted forest.  A_c = #ways in subtree(c) with edge (p,c)
//     unused, C_c = #ways with (p,c) used and the path continues below c.
//     The path may also stop at c itself: that option has weight A_c (nothing in
//     the subtree is affected) but must then be paired at p (a length-1 path is
//     illegal).  Per child the operator over the "open ends at p" basis is
//         A_c*I + A_c*(x + D) + C_c*(x + D + 1) = (A_c + C_c)*(1 + x + D)
//     so  A_u = T_k * prod(A_c + C_c),  C_u = k * T_{k-1} * prod(A_c + C_c),
//     with k = #children and T_k the number of involutions on k elements
//     (T_0=T_1=1, T_k = T_{k-1} + (k-1)T_{k-2}).
//  Cactus test: fundamental cycles of a DFS tree are edge-disjoint <=> cactus;
//  cover counts via tree difference, a tree edge covered >= 2 times => not one.
#include <cstdio>
#include <cstring>

static const int MOD = 998244353;
static const int MAXN = 500005;
static const int MAXE = 2000005;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static int T[ MAXN ];            // involution numbers mod MOD
static int head[MAXN], nxt[MAXE], too[MAXE], ecnt;
static int vis[MAXN], dep[MAXN], par[MAXN], parEdge[MAXN], curE[MAXN];
static int stk[MAXN], order[MAXN];
static int cover[MAXN];          // #fundamental cycles covering edge (par[u],u)
static int prod[MAXN], kchild[MAXN];
static long long A[MAXN], C[MAXN];

int main() {
    T[0] = 1; T[1] = 1;
    for (int i = 2; i < MAXN; i++)
        T[i] = (int)((T[i - 1] + (long long)(i - 1) * T[i - 2]) % MOD);

    int ntests = readInt();
    if (ntests < 0) return 0;
    while (ntests-- > 0) {
        int n = readInt(), m = readInt();
        if (n < 0) break;
        if (n <= 1) { printf("1\n"); continue; }
        ecnt = 0;
        for (int i = 0; i <= n; i++) head[i] = -1;
        for (int i = 0; i < m; i++) {
            int u = readInt(), v = readInt();
            too[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
            too[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
        }
        for (int i = 0; i <= n; i++) {
            vis[i] = 0; cover[i] = 0; prod[i] = 1; kchild[i] = 0;
        }

        int oc = 0;
        bool bad = false;
        long long ans = 1;
        for (int root = 1; root <= n && !bad; root++) {
            if (vis[root]) continue;
            int compBegin = oc;
            vis[root] = 1; dep[root] = 0; par[root] = 0; parEdge[root] = -1;
            curE[root] = head[root];
            int sp = 0;
            stk[sp++] = root;
            order[oc++] = root;
            while (sp > 0) {
                int u = stk[sp - 1];
                int e = curE[u];
                if (e == -1) { sp--; continue; }
                curE[u] = nxt[e];
                if (e == (parEdge[u] ^ 1)) continue;
                int v = too[e];
                if (vis[v]) {
                    if (dep[v] < dep[u]) { cover[u]++; cover[v]--; }
                    continue;
                }
                vis[v] = 1; dep[v] = dep[u] + 1; par[v] = u; parEdge[v] = e;
                curE[v] = head[v];
                order[oc++] = v;
                stk[sp++] = v;
            }
            // post-order: tree edge (par[u],u) is covered `cover[u]` times
            for (int i = oc - 1; i > compBegin; i--) {
                int u = order[i];
                cover[par[u]] += cover[u];
                if (cover[u] >= 2) bad = true;
            }
            if (bad) break;
            // DP over the bridge forest, reverse DFS order
            for (int i = oc - 1; i >= compBegin; i--) {
                int u = order[i];
                long long Au = (long long)T[kchild[u]] * prod[u] % MOD;
                long long Cu = 0;
                if (kchild[u] > 0)
                    Cu = (long long)kchild[u] * T[kchild[u] - 1] % MOD * prod[u] % MOD;
                A[u] = Au; C[u] = Cu;
                if (i > compBegin && cover[u] == 0) {   // (par[u],u) is a bridge
                    int p = par[u];
                    prod[p] = (int)((long long)prod[p] * ((Au + Cu) % MOD) % MOD);
                    kchild[p]++;
                }
            }
            for (int i = compBegin; i < oc; i++) {
                int u = order[i];
                if (u == root || cover[u] != 0) ans = ans * A[u] % MOD;
            }
        }
        printf("%lld\n", bad ? 0LL : ans);
    }
    return 0;
}
