// LOJ 3163 CEOI2019 Dynamic Diameter (offline deliverable, NOT submitted)
//
// Task: weighted tree, q online-decoded edge-weight updates, diameter after each.
//
// ---------------------------------------------------------------------------
// Algorithm: DFS walk depths + segment tree with range-add.
//
// Let a[1..2n-1] be the sequence of node depths along one DFS walk of the tree
// (append a node on entry, append its parent when returning from a child).
// Consecutive entries are always adjacent nodes, so for any i <= j the walk
// segment a[i..j] is a walk that enters and leaves the subtree of exactly
// LCA(node_i, node_j) at its shallowest entry, hence
//        min(a[i..j]) = depth(LCA(node_i, node_j))
// and therefore
//        dist(node_i, node_j) = a[i] + a[j] - 2*min(a[i..j]).
// Conversely every such expression is a distance, so
//        diameter = max_{i<=j} (a[i] + a[j] - 2*min(a[i..j]))
//                 = max_{i<=k<=j} (a[i] + a[j] - 2*a[k])          (k = argmin)
//
// Changing the weight of edge (parent(x), x) by delta adds delta to the depth
// of every node in subtree(x).  Inside the walk, all positions whose depth is
// that of a node of subtree(x) form one contiguous range [tin[x], tout[x]]
// (x's entry, then each child's block, then x's own depth after the child
// returns).  So one update = one range add on [tin[x], tout[x]].
//
// Segment node stores
//   mx  = max a
//   mn  = min a
//   X   = max_{i<=k}        (a[i] - 2*a[k])
//   Y   = max_{k<=j}        (a[j] - 2*a[k])
//   ans = max_{i<=k<=j}     (a[i] + a[j] - 2*a[k])
//
// Merge of left L and right R:
//   mx = max(L.mx, R.mx)
//   mn = min(L.mn, R.mn)
//   X  = max(L.X, R.X, L.mx - 2*R.mn)   (i,k both in L / both in R / i in L,k in R)
//   Y  = max(L.Y, R.Y, R.mx - 2*L.mn)   (k,j both in L / both in R / k in L,j in R)
//   ans= max(L.ans, R.ans,
//            L.X + R.mx,                (i,k in L, j in R)
//            L.mx + R.Y)                (i in L, k,j in R)
//   (i,k,j both inside one child are the child's ans; a cross triple where i is
//    in R cannot have j in L, so these four cases are exhaustive.)
//
// Lazy add d on a whole segment: every term gains d+d-2d = 0 for ans, while
// a[i]-2*a[k] gains -d, so  mx += d, mn += d, X -= d, Y -= d, ans unchanged.
//
// Correctness of the merge is inductive over the segment tree, and the root
// ans is exactly the diameter by the identity above.
//
// Complexity: O(n) build, O(log n) per update, O(n) memory.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;
static const int MAXL = 2 * MAXN + 5;

int n, q;
long long W;

int eu[MAXN], ev[MAXN];
long long ec[MAXN];
vector<pair<int, int> > adj[MAXN];   // (neighbour, input edge index)

int edgeChild[MAXN];                 // deeper endpoint of each input edge

long long a[MAXL];                   // DFS walk depths, 1-based
int tin[MAXN], tout[MAXN];
int walkLen;

// explicit DFS stack (no recursion: n can be 1e5)
int stNode[MAXN], stPar[MAXN], stPos[MAXN];
long long stDep[MAXN];

struct Node {
    long long mx, mn, X, Y, ans, lazy;
};

static Node tr[4 * MAXL];

static inline void pull(int o) {
    int l = o << 1, r = l | 1;
    tr[o].mx = max(tr[l].mx, tr[r].mx);
    tr[o].mn = min(tr[l].mn, tr[r].mn);
    tr[o].X = max(max(tr[l].X, tr[r].X), tr[l].mx - 2 * tr[r].mn);
    tr[o].Y = max(max(tr[l].Y, tr[r].Y), tr[r].mx - 2 * tr[l].mn);
    tr[o].ans = max(max(tr[l].ans, tr[r].ans),
                    max(tr[l].X + tr[r].mx, tr[l].mx + tr[r].Y));
}

static inline void applyAdd(int o, long long d) {
    tr[o].mx += d;
    tr[o].mn += d;
    tr[o].X -= d;
    tr[o].Y -= d;
    // tr[o].ans is invariant under adding d to every element
    tr[o].lazy += d;
}

static inline void push(int o) {
    if (tr[o].lazy != 0) {
        applyAdd(o << 1, tr[o].lazy);
        applyAdd(o << 1 | 1, tr[o].lazy);
        tr[o].lazy = 0;
    }
}

static void build(int o, int l, int r) {
    tr[o].lazy = 0;
    if (l == r) {
        long long v = a[l];
        tr[o].mx = tr[o].mn = v;
        tr[o].X = tr[o].Y = -v;
        tr[o].ans = 0;
        return;
    }
    int m = (l + r) >> 1;
    build(o << 1, l, m);
    build(o << 1 | 1, m + 1, r);
    pull(o);
}

static void update(int o, int l, int r, int ql, int qr, long long d) {
    if (ql <= l && r <= qr) {
        applyAdd(o, d);
        return;
    }
    push(o);
    int m = (l + r) >> 1;
    if (ql <= m) update(o << 1, l, m, ql, qr, d);
    if (qr > m) update(o << 1 | 1, m + 1, r, ql, qr, d);
    pull(o);
}

int main() {
    if (scanf("%d %d %lld", &n, &q, &W) != 3) return 0;

    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        long long c;
        scanf("%d %d %lld", &u, &v, &c);
        eu[i] = u;
        ev[i] = v;
        ec[i] = c;
        adj[u].push_back(make_pair(v, i));
        adj[v].push_back(make_pair(u, i));
    }

    // ---- one DFS walk of node depths, iterative ----
    walkLen = 0;
    int top = 0;
    stNode[0] = 1;
    stPar[0] = 0;
    stPos[0] = 0;
    stDep[0] = 0;
    tin[1] = ++walkLen;
    a[walkLen] = 0;
    while (top >= 0) {
        int u = stNode[top];
        if (stPos[top] < (int)adj[u].size()) {
            int v = adj[u][stPos[top]].first;
            int ei = adj[u][stPos[top]].second;
            stPos[top]++;
            if (v == stPar[top]) continue;
            edgeChild[ei] = v;
            long long nd = stDep[top] + ec[ei];
            tin[v] = ++walkLen;
            a[walkLen] = nd;
            ++top;
            stNode[top] = v;
            stPar[top] = u;
            stPos[top] = 0;
            stDep[top] = nd;
        } else {
            tout[u] = walkLen;
            --top;
            if (top >= 0) {
                // return to the parent: append the parent's depth
                ++walkLen;
                a[walkLen] = stDep[top];
            }
        }
    }

    build(1, 1, walkLen);

    long long last = 0;          // previous answer, 0 before the first query
    for (int i = 0; i < q; i++) {
        int d;
        long long e;
        scanf("%d %lld", &d, &e);

        // d' = (d + last) mod (n-1) + 1 ; e' = (e + last) mod w
        int ei = (int)(((long long)d + last) % (long long)(n - 1)) + 1;
        long long ne = (e + last) % W;

        long long delta = ne - ec[ei];
        if (delta != 0) {
            ec[ei] = ne;
            int v = edgeChild[ei];
            update(1, 1, walkLen, tin[v], tout[v], delta);
        }

        last = tr[1].ans;
        printf("%lld\n", last);
    }
    return 0;
}
