// Hydro bzoj-P3681 / BZOJ 3681 "Arietta" -- v2 (fast)
//
// Model
// -----
// A force i may play at most T_i notes taken from
//     { u : u in subtree(D_i), L_i <= H_u <= R_i }
// and every note may be played at most once.  Maximising the number of played
// notes is a maximum flow:
//     S -> force_i                                   cap T_i
//     force_i -> canonical pitch-segment nodes of version(D_i) covering
//                [L_i, R_i]                          INF
//     pitch node -> its children                     INF
//     note node -> T                                 cap 1
// A note node is shared by every version that contains the note, and its unit
// edge to T is what limits the note to one play.
//
// Why v1 was too slow (70 points, Time Exceeded)
// ----------------------------------------------
// v1 built the version of every subtree with dsu-on-tree + persistent insert:
// each note is inserted once per light edge on its root path (O(n log n)
// insertions) and every insertion copies a root-to-leaf path (log n nodes), so
// the graph had O(n log^2 n) nodes and edges.  Measured at n = m = 10000:
// 509909 nodes, 848569 edge pairs, and Dinic needed 17 BFS phases over 1.7M
// arcs -- 0.40 s locally, Time Exceeded on the judge (1 s limit).
//
// What changed
// ------------
// 1. version(u) is built by MERGING the children's segment trees and then
//    inserting H_u once.  A merge allocates a node only where the two note
//    sets really collide.  It is copy-on-write, so the children's versions
//    stay intact -- their nodes are still referenced by query edges that were
//    emitted for the children.  No "new node -> replaced node" INF edges are
//    needed any more: every node is created with its real children only.
// 2. the segment tree of a version is TRIMMED to the part that exists: a
//    segment holding a single note is represented by that note's own node, so
//    the empty tail of every insert path collapses into one pointer.  Query
//    decomposition knows a node that carries a pitch and only has to test that
//    pitch.  A version of k notes therefore has ~log2(k) levels, not log2(n).
//    Notes that share a pitch are interchangeable for the flow, so they are
//    given distinct consecutive positions in (pitch, id) order; a force asking
//    for pitch [L,R] asks for the rank range [rankOf[L], rankEnd[R]].  That
//    way no leaf ever holds several notes, which keeps the shared structure
//    shallow even when every note has the same pitch.
// 3. the graph is materialised in CSR arrays with int capacities, and nodes
//    unreachable from S are dropped before the flow.
// 4. the level graph is built by BFS FROM THE SINK over residual arcs
//    (lev[v] = residual distance v -> T, DFS follows lev[v] == lev[u] - 1).
//    Once the early phases have saturated most notes, the sink-side search
//    only walks the still live part of the version trees instead of all of
//    them; on the judge's biggest test this alone made the flow 10x cheaper.
//
// Result at n = m = 10000 (the judge's own Time Exceeded test #5): 147686
// nodes / 311594 edge pairs before pruning, ~84000 nodes / ~396000 arcs after,
// 0.03-0.05 s locally instead of 0.40 s, 16 Dinic phases instead of 17.

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

static const int INF = 1000000000;
static const int MAXN = 10005;

static int n, m;
static int chead[MAXN], cnext[MAXN];   // children of the original tree
static int ordn[MAXN];                 // preorder of the original tree
static int rootv[MAXN];                // version root (pitch tree) of a subtree

// ---------------- reader: getchar only ----------------
static int readInt() {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9')) c = getchar();
    if (c == EOF) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

// ---------------- graph while it is being built ----------------
static vector<int> lc, rc, pit;        // pitch tree children, pitch of a note node
static vector<int> efrom, eto, ecap;   // arcs; indices 2p and 2p+1 are a pair

static int newNode() {
    lc.push_back(0);
    rc.push_back(0);
    pit.push_back(0);
    return (int)lc.size() - 1;
}

static void addEdge(int u, int v, int c) {
    efrom.push_back(u); eto.push_back(v); ecap.push_back(c);
    efrom.push_back(v); eto.push_back(u); ecap.push_back(0);
}

// a node with no children stands for exactly one note (its pitch is in pit[])
static inline bool isNote(int x) { return lc[x] == 0 && rc[x] == 0; }

// merge two versions on [l,r]; only colliding segments are copied
static int mergeT(int a, int b, int l, int r) {
    if (!a) return b;
    if (!b) return a;
    if (l == r) {                      // two notes on the same pitch
        int c = newNode();
        addEdge(c, a, INF);
        addEdge(c, b, INF);
        return c;
    }
    int mid = (l + r) >> 1;
    int c = newNode();
    if (isNote(a)) {
        int pa = pit[a];
        if (isNote(b)) {
            int pb = pit[b];
            if ((pa <= mid) == (pb <= mid)) {      // same half, go deeper
                if (pa <= mid) lc[c] = mergeT(a, b, l, mid);
                else rc[c] = mergeT(a, b, mid + 1, r);
            } else if (pa <= mid) {                // different halves
                lc[c] = a; rc[c] = b;
            } else {
                lc[c] = b; rc[c] = a;
            }
        } else if (pa <= mid) {
            lc[c] = mergeT(a, lc[b], l, mid);
            rc[c] = rc[b];
        } else {
            lc[c] = lc[b];
            rc[c] = mergeT(a, rc[b], mid + 1, r);
        }
    } else if (isNote(b)) {
        int pb = pit[b];
        if (pb <= mid) {
            lc[c] = mergeT(lc[a], b, l, mid);
            rc[c] = rc[a];
        } else {
            lc[c] = lc[a];
            rc[c] = mergeT(rc[a], b, mid + 1, r);
        }
    } else {
        lc[c] = mergeT(lc[a], lc[b], l, mid);
        rc[c] = mergeT(rc[a], rc[b], mid + 1, r);
    }
    if (lc[c]) addEdge(c, lc[c], INF);
    if (rc[c]) addEdge(c, rc[c], INF);
    return c;
}

// copy-on-write insert of one note; an empty segment needs no new node at all
static int insNote(int o, int l, int r, int pos, int note) {
    if (!o) return note;               // trimmed: point straight at the note
    if (l == r) {
        int c = newNode();
        addEdge(c, o, INF);
        addEdge(c, note, INF);
        return c;
    }
    int mid = (l + r) >> 1;
    int c = newNode();
    if (isNote(o)) {                   // o sits wider than its own pitch
        int po = pit[o];
        if (po <= mid) {
            if (pos <= mid) lc[c] = insNote(o, l, mid, pos, note);
            else { lc[c] = o; rc[c] = note; }
        } else {
            if (pos > mid) rc[c] = insNote(o, mid + 1, r, pos, note);
            else { lc[c] = note; rc[c] = o; }
        }
    } else if (pos <= mid) {
        lc[c] = insNote(lc[o], l, mid, pos, note);
        rc[c] = rc[o];
    } else {
        lc[c] = lc[o];
        rc[c] = insNote(rc[o], mid + 1, r, pos, note);
    }
    if (lc[c]) addEdge(c, lc[c], INF);
    if (rc[c]) addEdge(c, rc[c], INF);
    return c;
}

// [L,R] of one version -> canonical segment nodes of that version
static void query(int node, int l, int r, int L, int R, int f) {
    if (!node) return;
    if (L <= l && r <= R) {
        addEdge(f, node, INF);
        return;
    }
    if (isNote(node)) {                // single note, test its pitch directly
        int p = pit[node];
        if (L <= p && p <= R) addEdge(f, node, INF);
        return;
    }
    int mid = (l + r) >> 1;
    if (L <= mid) query(lc[node], l, mid, L, R, f);
    if (R > mid) query(rc[node], mid + 1, r, L, R, f);
}

// ---------------- CSR flow graph ----------------
static int V, S, T;
static vector<int> gstart, gto, gcap, grev;
static vector<int> lev, iter_, que;

static void buildCSR(int nv) {
    int E = (int)efrom.size();
    gstart.assign(nv + 1, 0);
    for (int e = 0; e < E; ++e) ++gstart[efrom[e] + 1];
    for (int i = 0; i < nv; ++i) gstart[i + 1] += gstart[i];
    gto.resize(E);
    gcap.resize(E);
    grev.resize(E);
    vector<int> cur(gstart.begin(), gstart.end() - 1);
    vector<int> pos(E);
    for (int e = 0; e < E; ++e) {
        int p = cur[efrom[e]]++;
        pos[e] = p;
        gto[p] = eto[e];
        gcap[p] = ecap[e];
    }
    for (int e = 0; e < E; ++e) grev[pos[e]] = pos[e ^ 1];
    V = nv;
    que.assign(V, 0);
}

// keep only nodes reachable from S; the rest can never carry flow
static bool prune() {
    vector<char> mark(V, 0);
    int qh = 0, qt = 0;
    mark[S] = 1;
    que[qt++] = S;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = gstart[u]; e < gstart[u + 1]; ++e) {
            if (gcap[e] <= 0) continue;
            int v = gto[e];
            if (!mark[v]) { mark[v] = 1; que[qt++] = v; }
        }
    }
    if (!mark[T]) return false;
    vector<int> idmap(V, -1);
    int nv = 0;
    for (int i = 0; i < V; ++i) if (mark[i]) idmap[i] = nv++;
    vector<int> nf, nt, nc;
    nf.reserve(efrom.size());
    nt.reserve(efrom.size());
    nc.reserve(efrom.size());
    for (size_t p = 0; p * 2 < efrom.size(); ++p) {
        int a = idmap[efrom[2 * p]], b = idmap[eto[2 * p]];
        if (a < 0 || b < 0) continue;
        nf.push_back(a); nt.push_back(b); nc.push_back(ecap[2 * p]);
        nf.push_back(b); nt.push_back(a); nc.push_back(ecap[2 * p + 1]);
    }
    efrom.swap(nf);
    eto.swap(nt);
    ecap.swap(nc);
    S = idmap[S];
    T = idmap[T];
    buildCSR(nv);
    return true;
}

// lev[v] = residual distance from v to T
static bool bfs() {
    lev.assign(V, -1);
    int qh = 0, qt = 0;
    lev[T] = 0;
    que[qt++] = T;
    int dS = -1;
    while (qh < qt) {
        int v = que[qh++];
        int lv = lev[v];
        if (dS >= 0 && lv >= dS) continue;     // no shortest path is deeper
        for (int e = gstart[v]; e < gstart[v + 1]; ++e) {
            if (gcap[grev[e]] <= 0) continue;  // the arc (to -> v) is empty
            int u = gto[e];
            if (lev[u] < 0) {
                lev[u] = lv + 1;
                if (u == S) dS = lv + 1;
                que[qt++] = u;
            }
        }
    }
    return lev[S] >= 0;
}

static int dfs(int u, int f) {
    if (u == T) return f;
    int res = 0;
    for (int &i = iter_[u]; i < gstart[u + 1]; ++i) {
        int e = i;
        int v = gto[e];
        if (gcap[e] > 0 && lev[v] == lev[u] - 1) {
            int d = dfs(v, f < gcap[e] ? f : gcap[e]);
            if (d) {
                gcap[e] -= d;
                gcap[grev[e]] += d;
                res += d;
                f -= d;
                if (!f) return res;
            }
        }
    }
    lev[u] = -1;                       // nothing left from here in this phase
    return res;
}

static int hv[MAXN];                  // pitch of each note
static int rankOf[MAXN + 1];          // pitch -> first rank of that pitch
static int rankEnd[MAXN + 1];         // pitch -> last rank of that pitch

int main() {
    int x = readInt();
    if (x < 0) return 0;
    n = x;
    m = readInt();
    if (m < 0) return 0;
    for (int i = 2; i <= n; ++i) {
        int p = readInt();
        if (p < 1) p = 1;
        if (p > n) p = n;
        cnext[i] = chead[p];
        chead[p] = i;
    }
    for (int i = 1; i <= n; ++i) {
        int h = readInt();
        if (h < 1) h = 1;
        if (h > n) h = n;
        hv[i] = h;
    }
    // Notes that share a pitch are interchangeable for the flow, so give them
    // distinct positions in (pitch, id) order.  Every leaf of the pitch tree
    // then holds exactly one note, which keeps the shared structure shallow.
    // A force asking for pitch [L,R] asks for the contiguous rank range
    // [rankOf[L], rankEnd[R]].
    {
        int cnt[MAXN];
        for (int i = 1; i <= n; ++i) cnt[i] = 0;
        for (int i = 1; i <= n; ++i) ++cnt[hv[i]];
        int run = 0;
        for (int p = 1; p <= n; ++p) {
            rankOf[p] = run + 1;
            run += cnt[p];
            rankEnd[p] = run;
        }
        int nxt[MAXN];
        for (int p = 1; p <= n; ++p) nxt[p] = rankOf[p];
        for (int i = 1; i <= n; ++i) {
            int r = nxt[hv[i]]++;
            hv[i] = r;                 // hv now holds the rank of the note
        }
    }

    // preorder, iterative: a 10000 deep chain must not blow the stack
    int cnt = 0;
    {
        int st[MAXN];
        int sp = 0;
        st[sp++] = 1;
        while (sp) {
            int u = st[--sp];
            ordn[cnt++] = u;
            for (int v = chead[u]; v; v = cnext[v]) st[sp++] = v;
        }
    }

    // node 0 is the null segment node; 1 = S, 2 = T, 3..n+2 = note nodes
    lc.push_back(0);
    rc.push_back(0);
    pit.push_back(0);
    lc.reserve(600000); rc.reserve(600000); pit.reserve(600000);
    efrom.reserve(2000000); eto.reserve(2000000); ecap.reserve(2000000);

    S = newNode();
    T = newNode();
    for (int i = 1; i <= n; ++i) {
        int note = newNode();          // node id 2 + i
        pit[note] = hv[i];             // its rank, i.e. its leaf position
        addEdge(note, T, 1);
    }

    // bottom-up: merge the children's versions, then insert own note
    for (int i = cnt - 1; i >= 0; --i) {
        int u = ordn[i];
        int rt = 0;
        for (int v = chead[u]; v; v = cnext[v]) rt = mergeT(rt, rootv[v], 1, n);
        rt = insNote(rt, 1, n, pit[u + 2], u + 2);
        rootv[u] = rt;
    }

    for (int i = 0; i < m; ++i) {
        int L = readInt(), R = readInt(), D = readInt(), Tq = readInt();
        if (L < 1) L = 1;
        if (R > n) R = n;
        if (D < 1) D = 1;
        if (D > n) D = n;
        if (L > R) continue;
        int rl = rankOf[L], rr = rankEnd[R];
        if (rl > rr) continue;
        int f = newNode();
        addEdge(S, f, Tq);
        query(rootv[D], 1, n, rl, rr, f);
    }

    int nv = (int)lc.size();
    buildCSR(nv);
    vector<int>().swap(lc);
    vector<int>().swap(rc);
    vector<int>().swap(pit);
    bool sinkAlive = prune();
    vector<int>().swap(efrom);
    vector<int>().swap(eto);
    vector<int>().swap(ecap);

    int ans = 0;
    while (sinkAlive && bfs()) {
        iter_.assign(gstart.begin(), gstart.end() - 1);
        ans += dfs(S, INF);
    }
    printf("%d\n", ans);
    return 0;
}
