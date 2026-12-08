// LOJ #2359 NOIP2016 "Running Everyday" (Tian Tian Ai Pao Bu)
// Algorithm: LCA (binary lifting) + tree difference with two depth buckets.
//
// For a player (s, t) with l = LCA(s, t):
//   On the ascending segment s -> l (inclusive), the player reaches node u at
//   time dep[s] - dep[u], so he is seen iff w[u] == dep[s] - dep[u], i.e.
//   dep[s] == dep[u] + w[u].
//   On the descending segment l -> t (excluding l), the arrival time is
//   dep[s] - dep[l] + dep[u] - dep[l] = dep[s] + dep[u] - 2*dep[l], so he is
//   seen iff w[u] == dep[s] + dep[u] - 2*dep[l], i.e.
//   dep[s] - 2*dep[l] == w[u] - dep[u].
//   (At l both formulas agree, which is why the descending part excludes l.)
//
// Both conditions have the shape "key(player) == value(node)".  For each
// player we place markers on nodes so that the number of players satisfying
// the condition for node u equals the sum of markers inside subtree(u):
//   ascending : +1 at s, -1 at parent(l), both keyed by dep[s];
//   descending: +1 at t, -1 at l, both keyed by dep[s] - 2*dep[l].
// Proof: subtree(u) contains s but not parent(l) exactly when u lies on the
// path s..l; it contains t but not l exactly when u lies on the path l..t
// (u != l).  For any other u the two markers cancel or both are absent.
//
// A single DFS keeps two global frequency arrays (one per key space).
// While entering u we subtract the current frequency at the wanted key and
// after finishing the whole subtree we add it back; the difference is exactly
// the sum over subtree(u).  Markers sitting on u itself are added after the
// subtraction, so u is included, as required.
//
// Complexity: O((n + m) log n) time, O(n log n + m) memory.

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 300005;
static const int LOG = 20;

int n, m;
vector<int> adj[MAXN];
int dep[MAXN], par[MAXN];
int up[LOG][MAXN];
int w[MAXN];
int ans[MAXN];

// freq0: key = depth of the player start, range [0, n]
// freq1: key = dep[s] - 2*dep[l] + n, range [0, 2n]
int freq0[MAXN + 5];
int freq1[2 * MAXN + 5];

// Adjacency list of markers (each player creates at most 4 markers).
int evHead[MAXN], evNxt[4 * MAXN], evArr[4 * MAXN], evKey[4 * MAXN], evDelta[4 * MAXN];
int evCnt;

void addEvent(int u, int which, int key, int delta) {
    ++evCnt;
    evNxt[evCnt] = evHead[u];
    evHead[u] = evCnt;
    evArr[evCnt] = which;
    evKey[evCnt] = key;
    evDelta[evCnt] = delta;
}

void buildTree() {
    static int q[MAXN];
    int h = 0, t = 0;
    q[t++] = 1;
    par[1] = 0;
    dep[1] = 0;
    while (h < t) {
        int u = q[h++];
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            q[t++] = v;
        }
    }
    for (int v = 1; v <= n; ++v) up[0][v] = par[v];
    for (int j = 1; j < LOG; ++j)
        for (int v = 1; v <= n; ++v)
            up[j][v] = up[j - 1][up[j - 1][v]];
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int j = 0; j < LOG; ++j)
        if ((d >> j) & 1) a = up[j][a];
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; --j)
        if (up[j][a] != up[j][b]) {
            a = up[j][a];
            b = up[j][b];
        }
    return up[0][a];
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d%d", &u, &v) != 2) return 0;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &w[i]) != 1) return 0;
    }
    buildTree();

    for (int i = 0; i < m; ++i) {
        int s, t;
        if (scanf("%d%d", &s, &t) != 2) return 0;
        int l = lca(s, t);
        // ascending part: s .. l
        addEvent(s, 0, dep[s], +1);
        if (par[l] != 0) addEvent(par[l], 0, dep[s], -1);
        // descending part: l .. t, l excluded
        int key = dep[s] - 2 * dep[l] + n;
        addEvent(t, 1, key, +1);
        addEvent(l, 1, key, -1);
    }

    // Iterative DFS: positive value = enter, negative value = leave.
    static int st[2 * MAXN];
    int top = 0;
    st[top++] = 1;
    while (top > 0) {
        int x = st[--top];
        if (x > 0) {
            int u = x;
            int g0 = dep[u] + w[u];
            int g1 = w[u] - dep[u] + n;
            if (g0 <= n) ans[u] -= freq0[g0];
            ans[u] -= freq1[g1];
            for (int e = evHead[u]; e != 0; e = evNxt[e]) {
                if (evArr[e] == 0) freq0[evKey[e]] += evDelta[e];
                else freq1[evKey[e]] += evDelta[e];
            }
            st[top++] = -u;
            for (size_t i = 0; i < adj[u].size(); ++i) {
                int v = adj[u][i];
                if (v != par[u]) st[top++] = v;
            }
        } else {
            int u = -x;
            int g0 = dep[u] + w[u];
            int g1 = w[u] - dep[u] + n;
            if (g0 <= n) ans[u] += freq0[g0];
            ans[u] += freq1[g1];
        }
    }

    for (int i = 1; i <= n; ++i) {
        printf("%d", ans[i]);
        putchar(i == n ? '\n' : ' ');
    }
    return 0;
}
