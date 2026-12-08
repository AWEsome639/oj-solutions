// LibreOJ 2558 - "LNOI2014" LCA
//
// ---------------------------------------------------------------------------
// STATEMENT (short)
// ---------------------------------------------------------------------------
// Rooted tree with n nodes numbered 0..n-1, root = 0.  depth(v) is defined as
// (distance from root) + 1, so depth(root) = 1.  For q queries (l, r, z):
//      answer = sum_{i=l..r} depth(LCA(i, z))   modulo 201314.
//
// ---------------------------------------------------------------------------
// DERIVATION
// ---------------------------------------------------------------------------
// (1) For fixed i and z, put a = LCA(i, z).  The common ancestors of i and z
//     are exactly the nodes of the path root -> a, and depth(a) is the number
//     of nodes on root -> a, hence
//         depth(LCA(i, z)) = #(common ancestors of i and z).
// (2) Keep a counter cnt[u] for every node u.  "Inserting" vertex i means
//     adding 1 to cnt[u] for all u on the path root -> i.  Then
//         sum_{u on root->z} cnt[u]
//       = #{(u, i) : u ancestor of z and u ancestor of i}
//       = #(common ancestors of i and z) = depth(LCA(i, z)).
//     So inserting exactly the set S = {i : l <= i <= r} makes the path sum
//     root -> z equal to the requested answer; vertices outside S must not
//     be inserted.
// (3) Offline over i.  Define F(k, z) = sum_{i=0..k} depth(LCA(i, z)).
//     Insert vertices 0,1,...,n-1 in this order and answer F(k, z) whenever
//     needed.  Then
//         answer(l, r, z) = F(r, z) - F(l-1, z),   F(-1, z) = 0.
//     Nothing here depends on queries being online, so one sweep suffices.
// (4) Heavy-light decomposition turns the path root -> v into O(log n)
//     contiguous intervals of the HLD position order.  Two Fenwick trees over
//     a difference array support range add and range sum, so "add 1 on a
//     path" and "sum over a path" both cost O(log^2 n).  Total time
//     O((n + q) log^2 n), memory O(n).  With n, q <= 50000 this is about
//     1.3e7 elementary operations (about 0.1 s measured here).
// (5) Only additions and subtractions are used, so the non-prime modulus
//     201314 needs no inverse.  F(k, z) is non-decreasing in k and every term
//     is >= 1, hence F(r) - F(l-1) >= 0 for every valid l <= r; the final
//     normalization ((x % MOD) + MOD) % MOD is still kept as a cheap
//     defensive step (there is no silent clamping anywhere).
//
// ---------------------------------------------------------------------------
// IMPLEMENTATION NOTES
// ---------------------------------------------------------------------------
// * Everything is iterative: n = 50000 allows a chain of depth 50000, and a
//   recursive DFS would risk a stack overflow on the judge.
// * Fenwick entries hold signed 64-bit values because the difference array of
//   "path +1" updates is signed; prefix sums can reach sum_i depth(i) <= n^2.
// * Queries are bucketed by the sweep index: event (z, -1) at k = l-1 and
//   (z, +1) at k = r, stored at position k+1 of ev[].  A query with l = 0
//   only needs the +1 event because F(-1) = 0.
//
// ---------------------------------------------------------------------------
// TEST DATA (official statement): 5 files with n = q = 10000, 20000, 30000,
// 40000, 50000; 1000 ms / 128 MiB; checker "lines"; no file IO; no subtasks.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

enum { MAXN = 50005 };
static const int MOD = 201314;

int n, q;
vector<int> childList[MAXN];
int par[MAXN];
int sz[MAXN], heavy[MAXN], headOf[MAXN], posOf[MAXN];
int ord[MAXN];

// Fenwick trees over the difference array.  A range add [l, r] += v and a
// range sum [l, r] are both needed, so two trees are kept:
//     bitA stores d[i],  bitB stores d[i] * (i - 1),
// and prefixSum(x) = x * sumA(x) - sumB(x).
long long bitA[MAXN], bitB[MAXN];

static inline void bitAdd(long long *t, int i, long long v) {
    for (; i <= n; i += i & -i) t[i] += v;
}
static inline long long bitSum(const long long *t, int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}
static inline void rangeAdd(int l, int r, long long v) {
    if (l > r) return;
    bitAdd(bitA, l, v);
    bitAdd(bitB, l, v * (long long)(l - 1));
    if (r + 1 <= n) {
        bitAdd(bitA, r + 1, -v);
        bitAdd(bitB, r + 1, -v * (long long)r);
    }
}
static inline long long prefixSum(int x) {
    if (x <= 0) return 0;
    return bitSum(bitA, x) * (long long)x - bitSum(bitB, x);
}
static inline long long rangeSum(int l, int r) {
    if (l > r) return 0;
    return prefixSum(r) - prefixSum(l - 1);
}

// Add v on the whole path root -> u.
static inline void pathAdd(int u, long long v) {
    while (headOf[u] != 0) {
        rangeAdd(posOf[headOf[u]], posOf[u], v);
        u = par[headOf[u]];
    }
    rangeAdd(posOf[0], posOf[u], v);
}

// Sum of cnt[] over the path root -> u.
static inline long long pathSum(int u) {
    long long s = 0;
    while (headOf[u] != 0) {
        s += rangeSum(posOf[headOf[u]], posOf[u]);
        u = par[headOf[u]];
    }
    s += rangeSum(posOf[0], posOf[u]);
    return s;
}

struct Event {
    int z;
    int sign;
    int id;
};

int main() {
    if (scanf("%d%d", &n, &q) != 2) return 0;

    par[0] = -1;
    for (int v = 1; v < n; ++v) {
        int p;
        scanf("%d", &p);
        par[v] = p;
        childList[p].push_back(v);
    }

    // Top-down order (parents before children), then subtree sizes / heavy son
    // in reverse order.
    int cnt = 0;
    int stackBuf[MAXN];
    int top = 0;
    stackBuf[top++] = 0;
    while (top > 0) {
        int u = stackBuf[--top];
        ord[cnt++] = u;
        for (size_t j = 0; j < childList[u].size(); ++j) {
            stackBuf[top++] = childList[u][j];
        }
    }
    for (int i = 0; i < n; ++i) {
        sz[i] = 1;
        heavy[i] = -1;
    }
    for (int i = n - 1; i > 0; --i) {
        int u = ord[i];
        int p = par[u];
        sz[p] += sz[u];
        if (heavy[p] == -1 || sz[u] > sz[heavy[p]]) heavy[p] = u;
    }

    // Assign HLD positions.  Every heavy chain occupies one contiguous block.
    int timer = 0;
    int stack2[MAXN];
    int top2 = 0;
    stack2[top2++] = 0;
    headOf[0] = 0;
    while (top2 > 0) {
        int h = stack2[--top2];
        for (int v = h; v != -1; v = heavy[v]) {
            headOf[v] = h;
            posOf[v] = ++timer;
            for (size_t j = 0; j < childList[v].size(); ++j) {
                int c = childList[v][j];
                if (c != heavy[v]) stack2[top2++] = c;
            }
        }
    }

    static vector<Event> ev[MAXN];
    static long long ans[MAXN];
    static bool emptyRange[MAXN];

    for (int qi = 0; qi < q; ++qi) {
        int l, r, z;
        scanf("%d%d%d", &l, &r, &z);
        if (l > r) {
            // Sum over an empty index set is 0 by definition.
            emptyRange[qi] = true;
            continue;
        }
        if (l > 0) ev[l].push_back(Event{z, -1, qi});      // k = l-1
        ev[r + 1].push_back(Event{z, +1, qi});             // k = r
    }

    // Sweep k = -1, 0, 1, ..., n-1.  ev[k+1] holds the queries answered after
    // vertex k has been inserted.
    for (int kk = 0; kk <= n; ++kk) {
        if (kk > 0) pathAdd(kk - 1, 1);
        for (size_t j = 0; j < ev[kk].size(); ++j) {
            const Event &e = ev[kk][j];
            ans[e.id] += (long long)e.sign * pathSum(e.z);
        }
    }

    for (int qi = 0; qi < q; ++qi) {
        if (emptyRange[qi]) {
            printf("0\n");
            continue;
        }
        long long v = ans[qi] % MOD;
        if (v < 0) v += MOD;
        printf("%lld\n", v);
    }
    return 0;
}
