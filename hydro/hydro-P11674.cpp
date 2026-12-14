// Hydro luogu-P11674 / Luogu P11674
// [USACO25JAN] Reachable Pairs G
//
// We are given an undirected graph with N vertices and M edges, and a binary
// string s.  At time t = 1..N vertex t is removed.  If s[t] = 0 nothing else
// happens.  If s[t] = 1, all current neighbours of t are pairwise joined by new
// edges (a clique) just before t is deleted (and then all edges of t vanish).
// Before each time t we must print the number of unordered pairs of still
// present vertices that are connected.
//
// Limits: N <= 2e5, M <= 4e5, 256 MB, 2 s.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Work backwards in time.  Just before time t the present vertices are exactly
// t..N.  A vertex u < t has already been removed, but when s[u] = 1 its removal
// merged all of its current neighbours into one clique, so it keeps acting as a
// connector forever.  Vertices with s[u] = 0 disappear for good.
//
// Claim.  Just before time t, connectivity among the present vertices equals
// connectivity in the original graph induced by the active set
//     present vertices {t..N}  union  ghost vertices {u < t : s[u] = 1}.
//
// Sketch.  (=>) Original edges between present vertices still exist, and every
// fill edge joins two current neighbours of a removed vertex u with s[u] = 1,
// so it can be replaced by the original 2-edge path through the ghost u.
// Mapping each edge this way turns every current path into an original path
// whose internal vertices are all active.
// (<=) Take an original path with active internal vertices and process the
// ghost vertices on it in increasing label order.  When the first ghost u is
// removed, both of its path neighbours have larger labels or are present
// endpoints, so they are still present and the fill step creates a direct edge
// between them; contract u and continue.  At the end the path consists only of
// present vertices joined by original or fill edges that still exist, so the
// endpoints are connected just before time t.
//
// As t decreases, vertices are only inserted and components are only merged,
// so a DSU over the active set solves the whole problem:
//
//   * Insert every vertex with s = 1 at the very beginning (it is a ghost for
//     all times after its own removal) and union all original edges between two
//     such vertices.
//   * For t = N down to 1 insert vertex t (already inserted if s[t] = 1) and
//     union it with every already active neighbour.  A vertex is active iff it
//     was inserted: labels > t, or s = 1.
//   * Each DSU component stores how many *present* vertices it contains, that
//     is, vertices with label >= t.  Merging two components with a and b present
//     vertices creates a*b new cross pairs; unite() accumulates those.  Making
//     t present then creates exactly presentCount(component(t)) new pairs (t
//     together with each present vertex of its component), and the running
//     total becomes answer[t].
//
// Every original edge is examined O(1) times (once when the smaller endpoint is
// inserted, or during the initial ghost unions), hence:
//     time  O((N + M) * alpha(N))
//     space O(N + M)
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200000 + 5;

int n, m;
char s[MAXN];
vector<int> adj[MAXN];

// DSU over active (present or s = 1 ghost) vertices.
int dsuParent[MAXN], dsuSize[MAXN], presentCnt[MAXN];
bool active_[MAXN];

long long totalPairs;
long long answer_[MAXN];

int findRoot(int x) {
    int r = x;
    while (dsuParent[r] != r) r = dsuParent[r];
    while (dsuParent[x] != x) {
        int nxt = dsuParent[x];
        dsuParent[x] = r;
        x = nxt;
    }
    return r;
}

void unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return;
    if (dsuSize[a] < dsuSize[b]) swap(a, b);
    totalPairs += (long long)presentCnt[a] * presentCnt[b];
    dsuParent[b] = a;
    dsuSize[a] += dsuSize[b];
    presentCnt[a] += presentCnt[b];
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    scanf("%s", s + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        dsuParent[i] = i;
        dsuSize[i] = 1;
        presentCnt[i] = 0;
        active_[i] = (s[i] == '1');
    }

    // Ghosts are active from the start; union edges between two ghosts.
    for (int i = 1; i <= n; i++) {
        if (s[i] != '1') continue;
        for (int u : adj[i]) {
            if (u > i && s[u] == '1') unite(i, u);
        }
    }

    for (int t = n; t >= 1; t--) {
        if (s[t] == '0') {
            // t appears as an ordinary vertex at time t; it will be gone for
            // all later times, which are already processed.
            active_[t] = true;
            for (int u : adj[t]) {
                if (active_[u]) unite(t, u);
            }
        }
        // Vertex t becomes present now (it was a ghost if s[t] = 1).
        int r = findRoot(t);
        totalPairs += presentCnt[r];
        presentCnt[r]++;
        answer_[t] = totalPairs;
    }

    for (int t = 1; t <= n; t++) printf("%lld\n", answer_[t]);
    return 0;
}
