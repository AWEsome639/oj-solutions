// BZOJ P3653 "Tan Xiao Feng Sheng" (talking and laughing)
//
// Query (p,k): count ordered triples (a,b,c), pairwise distinct, with
//   a = p, a and b both strict ancestors of c, dist(a,b) <= k.
//
// a = p forces c to be a strict descendant of p, and b must be a strict
// ancestor of c that is at distance <= k from p.  Two disjoint cases:
//
//   case 1: b is a proper ancestor of p (distance 1..dep[p]).
//           Every strict descendant of p also has b as ancestor, so it
//           contributes (sz[p]-1) per choice of b, i.e.
//               min(k, dep[p]) * (sz[p]-1).
//   case 2: b is a proper descendant of p with dep[b]-dep[p] <= k; then c
//           must be a strict descendant of b, giving (sz[b]-1) choices:
//               sum over v in subtree(p), 0 < dep[v]-dep[p] <= k of (sz[v]-1).
//
// Let F(D,p) = sum of (sz[v]-1) over v in subtree(p) with dep[v] <= D.
// Because p is the only subtree node with depth dep[p], F(dep[p],p) =
// sz[p]-1, hence
//   answer = min(k,dep[p])*(sz[p]-1) + F(min(dep[p]+k,maxdep), p) - (sz[p]-1).
//
// All F() calls are answered offline: sweep depth thresholds upwards, insert
// nodes into a Fenwick tree indexed by DFS entry time, ask subtree range sums.
// O((n+q) log n) time, O(n) memory.

#include <cstdio>

static const int MAXN = 300005;

int n, q;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
int par[MAXN], dep[MAXN], sz[MAXN], tin[MAXN], ord[MAXN], stk[MAXN];

int depCnt[MAXN], depStart[MAXN + 1], byDep[MAXN];
int qCnt[MAXN], qStart[MAXN + 1], byQ[MAXN];
int qp[MAXN], qk[MAXN], qD[MAXN];
long long ans[MAXN];
long long bit[MAXN];

static void bitAdd(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}
static long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    if (scanf("%d%d", &n, &q) != 2) return 0;

    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d%d", &u, &v) != 2) return 0;
        to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }

    // Iterative DFS preorder from the root; a preorder keeps every subtree
    // contiguous, so subtree(p) == tin[p] .. tin[p]+sz[p]-1.
    int cnt = 0, top = 0;
    par[1] = 0; dep[1] = 0; stk[top++] = 1;
    while (top) {
        int v = stk[--top];
        tin[v] = cnt; ord[cnt++] = v;
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == par[v]) continue;
            par[u] = v; dep[u] = dep[v] + 1; stk[top++] = u;
        }
    }

    for (int i = 1; i <= n; ++i) sz[i] = 1;
    for (int i = cnt - 1; i > 0; --i) sz[par[ord[i]]] += sz[ord[i]];

    int maxdep = 0;
    for (int i = 1; i <= n; ++i) if (dep[i] > maxdep) maxdep = dep[i];

    // bucket nodes by depth
    for (int d = 0; d <= maxdep; ++d) depCnt[d] = 0;
    for (int i = 1; i <= n; ++i) ++depCnt[dep[i]];
    depStart[0] = 0;
    for (int d = 0; d <= maxdep; ++d) depStart[d + 1] = depStart[d] + depCnt[d];
    for (int d = 0; d <= maxdep; ++d) depCnt[d] = depStart[d];
    for (int i = 1; i <= n; ++i) byDep[depCnt[dep[i]]++] = i;

    // read queries, bucket them by threshold D = min(dep[p]+k, maxdep)
    for (int i = 0; i < q; ++i) {
        int p, k;
        if (scanf("%d%d", &p, &k) != 2) return 0;
        qp[i] = p; qk[i] = k;
        int D = dep[p] + k;
        if (D > maxdep) D = maxdep;
        qD[i] = D;
        ++qCnt[D];
    }
    qStart[0] = 0;
    for (int d = 0; d <= maxdep; ++d) qStart[d + 1] = qStart[d] + qCnt[d];
    for (int d = 0; d <= maxdep; ++d) qCnt[d] = qStart[d];
    for (int i = 0; i < q; ++i) byQ[qCnt[qD[i]]++] = i;

    for (int d = 0; d <= maxdep; ++d) {
        for (int idx = depStart[d]; idx < depStart[d + 1]; ++idx) {
            int v = byDep[idx];
            if (sz[v] > 1) bitAdd(tin[v] + 1, (long long)sz[v] - 1);
        }
        for (int idx = qStart[d]; idx < qStart[d + 1]; ++idx) {
            int i = byQ[idx], p = qp[i];
            long long f = bitSum(tin[p] + sz[p]) - bitSum(tin[p]);
            long long anc = (qk[i] < dep[p]) ? qk[i] : dep[p];
            ans[i] = f - ((long long)sz[p] - 1) + anc * ((long long)sz[p] - 1);
        }
    }

    for (int i = 0; i < q; ++i) printf("%lld\n", ans[i]);
    return 0;
}
