// Hydro bzoj-P3681 / BZOJ 3681 "Arietta"
//
// Model
// -----
// A "force" i may play at most T_i notes taken from
//     { u : u in subtree(D_i), L_i <= H_u <= R_i }.
// Each note can be played at most once overall (the sample hint assigns
// disjoint notes to the two forces; the standard accepted model is a
// bipartite b-matching).  Maximising the number of played notes is exactly a
// max-flow:
//     source -> force_i          capacity T_i
//     force_i -> pitch-tree nodes covering [L_i,R_i] of version root[D_i]
//     pitch-tree node -> its two children                     INF
//     pitch-tree leaf (note u) -> aux[u]                       INF
//     aux[u] -> sink                                           capacity 1
// The aux node is essential: the same note u appears as a leaf in every
// version of every ancestor, but all those copies must share one unit.
//
// Building the versions without O(n^2) memory
// -------------------------------------------
// dsu on tree (small-to-large).  For a node u, its version is the pitch
// segment tree of all notes in subtree(u).  Take the heavy child's version
// and insert H_u persistently; every node of a light child's subtree is then
// inserted one by one.  A node is re-inserted only once per light edge on its
// root path, so there are O(n log n) insertions; each persistent insertion
// copies one root-to-leaf path, giving O(n log^2 n) nodes and edges.
//
// Persistence detail: when a new node is created it also gets an edge to the
// old node it replaces (INF).  A query may stop at any node of the version,
// old or new, so both "old content" and "the newly inserted leaf" must be
// reachable from every new node on the copied path.
//
// Complexity: O(n log^2 n) nodes/edges, Dinic on that graph.

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

static const int INF = 1000000000;
static const int MAXN = 10005;

int n, m;
int H[MAXN];
int qL[MAXN], qR[MAXN], qD[MAXN], qT[MAXN];

vector<int> tree[MAXN];          // original rooted tree
int sz[MAXN], heavy[MAXN], tin[MAXN], ord[MAXN];
int rootv[MAXN];                 // version root (pitch segtree) of each subtree
int auxn[MAXN];                  // auxiliary node of each note

// ---------------- flow graph ----------------
// node 0 is the "null" segment-tree node and is never used by the flow
vector<int> lc, rc;              // pitch segment tree children
vector<int> ghead;               // adjacency head per node
vector<int> eto, enxt, ecap;     // edges (pairs, e^1 is the reverse edge)
int S, T;                        // source / sink

int newNode() {
    lc.push_back(0);
    rc.push_back(0);
    ghead.push_back(-1);
    return (int)lc.size() - 1;
}

void addEdge(int u, int v, int c) {
    eto.push_back(v); ecap.push_back(c); enxt.push_back(ghead[u]);
    ghead[u] = (int)eto.size() - 1;
    eto.push_back(u); ecap.push_back(0); enxt.push_back(ghead[v]);
    ghead[v] = (int)eto.size() - 1;
}

// persistent insert of note "note" (pitch pos) into version oldRoot
int insertNote(int oldRoot, int pos, int note) {
    int newRoot = newNode();
    if (oldRoot) {
        lc[newRoot] = lc[oldRoot];
        rc[newRoot] = rc[oldRoot];
        addEdge(newRoot, oldRoot, INF);   // new version reaches all old notes
    }
    int oc = oldRoot, nc = newRoot;
    int l = 1, r = n;
    while (l < r) {
        int mid = (l + r) >> 1;
        int dir = (pos > mid) ? 1 : 0;
        int och = oc ? (dir ? rc[oc] : lc[oc]) : 0;
        int nn = newNode();
        if (och) {
            lc[nn] = lc[och];
            rc[nn] = rc[och];
            addEdge(nn, och, INF);        // the replaced node keeps old notes
        }
        addEdge(nc, nn, INF);             // copied path down to the new leaf
        if (dir) rc[nc] = nn; else lc[nc] = nn;
        oc = och; nc = nn;
        if (dir) l = mid + 1; else r = mid;
    }
    addEdge(nc, auxn[note], INF);         // a leaf copy reaches the shared note
    return newRoot;
}

// decompose [L,R] of one version, force -> canonical nodes
void query(int node, int l, int r, int L, int R, int fnode) {
    if (!node) return;
    if (L <= l && r <= R) {
        addEdge(fnode, node, INF);
        return;
    }
    int mid = (l + r) >> 1;
    if (L <= mid) query(lc[node], l, mid, L, R, fnode);
    if (R > mid) query(rc[node], mid + 1, r, L, R, fnode);
}

// ---------------- Dinic ----------------
vector<int> dep, cur, que;

bool bfs() {
    int N = (int)lc.size();
    dep.assign(N, 0);
    que.assign(N, 0);
    int qh = 0, qt = 0;
    dep[S] = 1;
    que[qt++] = S;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = ghead[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (ecap[e] > 0 && !dep[v]) {
                dep[v] = dep[u] + 1;
                que[qt++] = v;
            }
        }
    }
    return dep[T] != 0;
}

int dfs(int u, int f) {
    if (u == T) return f;
    int res = 0;
    for (int &e = cur[u]; e != -1; e = enxt[e]) {
        int v = eto[e];
        if (ecap[e] > 0 && dep[v] == dep[u] + 1) {
            int d = dfs(v, f < ecap[e] ? f : ecap[e]);
            if (d) {
                ecap[e] -= d;
                ecap[e ^ 1] += d;
                f -= d;
                res += d;
                if (!f) return res;
            }
        }
    }
    return res;
}

int main() {
    // Old BZOJ data files may carry the literal "Uncompress" header.
    char tok[64];
    if (scanf("%63s", tok) != 1) return 0;
    if (strncmp(tok, "Uncompress", 10) == 0) {
        // header alone, or fused with the first number ("Uncompress5")
        if (tok[10] != '\0') {
            n = atoi(tok + 10);
            if (scanf("%d", &m) != 1) return 0;
        } else if (scanf("%d%d", &n, &m) != 2) {
            return 0;
        }
    } else {
        n = atoi(tok);
        if (scanf("%d", &m) != 1) return 0;
    }

    for (int i = 2; i <= n; ++i) {
        int p;
        scanf("%d", &p);
        tree[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i) scanf("%d", &H[i]);
    for (int i = 0; i < m; ++i) scanf("%d%d%d%d", &qL[i], &qR[i], &qD[i], &qT[i]);

    // iterative preorder, so a 10000-deep chain cannot overflow the stack
    int cnt = 0;
    {
        vector<int> st;
        st.push_back(1);
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            ord[cnt] = u;
            tin[u] = cnt;
            ++cnt;
            for (size_t i = 0; i < tree[u].size(); ++i) st.push_back(tree[u][i]);
        }
    }
    // subtree sizes and heavy child (children come after the parent in ord)
    for (int i = cnt - 1; i >= 0; --i) {
        int u = ord[i];
        sz[u] = 1;
        int hv = 0;
        for (size_t j = 0; j < tree[u].size(); ++j) {
            int v = tree[u][j];
            sz[u] += sz[v];
            if (!hv || sz[v] > sz[hv]) hv = v;
        }
        heavy[u] = hv;
    }

    // node 0 = null, then source, sink, then one aux node per note
    lc.push_back(0);
    rc.push_back(0);
    ghead.push_back(-1);
    lc.reserve(1400000); rc.reserve(1400000); ghead.reserve(1400000);
    eto.reserve(4000000); enxt.reserve(4000000); ecap.reserve(4000000);
    S = newNode();
    T = newNode();
    for (int i = 1; i <= n; ++i) auxn[i] = newNode();

    // dsu on tree, bottom-up: heavy version + persistent inserts
    for (int i = cnt - 1; i >= 0; --i) {
        int u = ord[i];
        int rt = heavy[u] ? insertNote(rootv[heavy[u]], H[u], u)
                          : insertNote(0, H[u], u);
        for (size_t j = 0; j < tree[u].size(); ++j) {
            int v = tree[u][j];
            if (v == heavy[u]) continue;
            for (int k = tin[v], e = tin[v] + sz[v]; k < e; ++k)
                rt = insertNote(rt, H[ord[k]], ord[k]);
        }
        rootv[u] = rt;
    }

    // every copy of a note funnels through its aux node, which has capacity 1
    for (int i = 1; i <= n; ++i) addEdge(auxn[i], T, 1);

    for (int i = 0; i < m; ++i) {
        int f = newNode();
        addEdge(S, f, qT[i]);
        query(rootv[qD[i]], 1, n, qL[i], qR[i], f);
    }

    int flow = 0;
    while (bfs()) {
        cur = ghead;
        flow += dfs(S, INF);
    }
    printf("%d\n", flow);
    return 0;
}
