// LibreOJ 10081 [YBT 3.2 Exercise 7] Roads and Routes (USACO 2011 Jan Gold)
// Original: USACO 2011 January Gold "Roads and Routes"
// ---------------------------------------------------------------------------
// Input:  T R P S  (T towns, R two-way roads with cost >= 0, P one-way routes
//                   with possibly negative cost, start town S)
// Output: T lines, min cost to reach town i, or "NO PATH".
// Limits: T <= 25000, R,P <= 50000, road cost in [0,1e4], route cost in [-1e4,1e4]
// Time 1000 ms / Memory 512 MiB. Standard IO (no freopen).
//
// ---------------------------- ALGORITHM ------------------------------------
// Contract from the statement: if a route goes A -> B then B can never come
// back to A (using roads and routes).  Roads are two-way and non-negative.
//
// 1) Shrink every connected component of the *road* graph (union-find).  All
//    road edges live inside one component, so inside a component every edge
//    weight is >= 0 and Dijkstra is valid.
// 2) A route A -> B cannot have both ends in the same component: otherwise B
//    reaches A by roads only, contradicting the contract.  Hence the quotient
//    graph "component -> component" (one arc per route) is a DAG: any path in
//    the original graph visits components in nondecreasing topological order.
// 3) Topologically sort the components.  Process components in that order.
//    For a component C, push every vertex of C whose dist is already finite
//    into a binary heap, run Dijkstra using only road edges of C; when a
//    vertex u is finalised (popped with the current dist), relax every route
//    leaving u.  The route target sits in a later component, so its label is
//    only a candidate until that component is processed; that is exactly when
//    all incoming routes of C have already been relaxed (their sources are in
//    strictly earlier components).
//
// Correctness: induction on the topological order.  Assume that before
// processing C every vertex outside C has its final distance label (true for
// components already closed: Dijkstra with non-negative intra edges gives
// final labels, and all route relaxations out of a closed component have been
// performed).  Then the multi-source Dijkstra inside C computes the true
// shortest distances of C: a shortest path enters C at most once (components
// are visited in topological order, no re-entry), and after entering it only
// uses intra-component roads.  Route relaxations leaving C are applied at the
// moment their source label becomes final, and they only create candidate
// labels for later components, so they never disturb a closed component.
//
// Complexity: O((T + R + P) log T) time, O(T + R + P) memory.
// No negative cycles can exist: roads are >= 0 and routes form a DAG, so the
// shortest paths are well defined (this is also what makes Dijkstra legal).
// ---------------------------------------------------------------------------
// Sub-task / data-class coverage (judgeInfo.subtasks = null: the problem is
// scored as a whole, so the table below lists the data classes instead):
//   * T = 1, S = 1                         -> covered by ans01
//   * no roads (every town its own comp)   -> covered by ans02
//   * no routes (P = 0, pure Dijkstra)     -> covered by ans03
//   * unreachable towns ("NO PATH")        -> covered by every ans*
//   * route chains across many components  -> ans04, ans05
//   * routes with negative weight merging  -> ans06, ans07
//   * zero weight roads / duplicate edges  -> ans08
//   * max size T=25000 R=P=50000           -> ans09 (perf / ASan run)
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 25005;
static const long long INF = (long long)4e18;

struct Arc {
    int to;
    int w;
};

static int T, R, P, S;
static int par[MAXN];

static vector<Arc> roadAdj[MAXN];   // intra-component roads, weight >= 0
static vector<Arc> routeAdj[MAXN];  // one-way routes, may be negative

static vector<int> compNodes[MAXN];
static vector<int> compArc[MAXN];
static int compId[MAXN];
static int indeg[MAXN];
static int order[MAXN];

static long long dist_[MAXN];

static int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static void unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a != b) par[a] = b;
}

// ------------------------------ fast input ---------------------------------
static char inBuf[1 << 16];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return inBuf[inPos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int sgn = 1;
    if (c == '-') {
        sgn = -1;
        c = gc();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    out = (int)(x * sgn);
    return true;
}

int main() {
    if (!readInt(T)) return 0;
    readInt(R);
    readInt(P);
    readInt(S);

    for (int i = 1; i <= T; ++i) par[i] = i;

    for (int i = 0; i < R; ++i) {
        int a, b, c;
        readInt(a);
        readInt(b);
        readInt(c);
        unite(a, b);
        Arc e;
        e.to = b;
        e.w = c;
        roadAdj[a].push_back(e);
        e.to = a;
        roadAdj[b].push_back(e);
    }

    // Compress the road components into ids 0..nc-1 (one id per DSU root).
    int nc = 0;
    for (int i = 1; i <= T; ++i) compId[i] = -1;
    for (int i = 1; i <= T; ++i) {
        int r = findRoot(i);
        if (compId[r] < 0) compId[r] = nc++;
    }
    for (int i = 1; i <= T; ++i) compId[i] = compId[findRoot(i)];
    for (int i = 1; i <= T; ++i) compNodes[compId[i]].push_back(i);

    // Read routes, build the quotient DAG.
    for (int i = 0; i < P; ++i) {
        int a, b, c;
        readInt(a);
        readInt(b);
        readInt(c);
        Arc e;
        e.to = b;
        e.w = c;
        routeAdj[a].push_back(e);
        int ca = compId[a], cb = compId[b];
        if (ca != cb) {
            compArc[ca].push_back(cb);
            ++indeg[cb];
        }
        // ca == cb is impossible under the statement contract; if it happens
        // the route is still kept (Dijkstra of the component would need to be
        // run again), but the contract rules it out.
    }

    // Kahn topological order of the components.
    int qh = 0, qt = 0;
    for (int c = 0; c < nc; ++c)
        if (indeg[c] == 0) order[qt++] = c;
    while (qh < qt) {
        int c = order[qh++];
        for (size_t k = 0; k < compArc[c].size(); ++k) {
            int d = compArc[c][k];
            if (--indeg[d] == 0) order[qt++] = d;
        }
    }
    // Defensive: the contract guarantees a DAG, but never drop vertices.
    if (qt < nc) {
        static bool placed[MAXN];
        for (int k = 0; k < qt; ++k) placed[order[k]] = true;
        for (int c = 0; c < nc; ++c)
            if (!placed[c]) order[qt++] = c;
    }

    for (int i = 1; i <= T; ++i) dist_[i] = INF;
    dist_[S] = 0;

    typedef pair<long long, int> State;  // (distance, vertex)
    for (int oi = 0; oi < qt; ++oi) {
        int c = order[oi];
        priority_queue<State, vector<State>, greater<State> > heap;
        for (size_t k = 0; k < compNodes[c].size(); ++k) {
            int v = compNodes[c][k];
            if (dist_[v] < INF) heap.push(State(dist_[v], v));
        }
        while (!heap.empty()) {
            State cur = heap.top();
            heap.pop();
            long long d = cur.first;
            int u = cur.second;
            if (d != dist_[u]) continue;  // stale entry
            for (size_t k = 0; k < roadAdj[u].size(); ++k) {
                int v = roadAdj[u][k].to;
                long long nd = d + roadAdj[u][k].w;
                if (nd < dist_[v]) {
                    dist_[v] = nd;
                    heap.push(State(nd, v));
                }
            }
            for (size_t k = 0; k < routeAdj[u].size(); ++k) {
                int v = routeAdj[u][k].to;
                long long nd = d + routeAdj[u][k].w;
                if (nd < dist_[v]) {
                    dist_[v] = nd;
                    if (compId[v] == c) heap.push(State(nd, v));  // unreachable under contract
                }
            }
        }
    }

    // ----------------------------- output ----------------------------------
    static char outBuf[1 << 16];
    int outLen = 0;
    for (int i = 1; i <= T; ++i) {
        if (dist_[i] >= INF) {
            const char *msg = "NO PATH\n";
            for (int k = 0; msg[k]; ++k) {
                outBuf[outLen++] = msg[k];
                if (outLen == (int)sizeof(outBuf)) {
                    fwrite(outBuf, 1, outLen, stdout);
                    outLen = 0;
                }
            }
        } else {
            // long long -> decimal, non-negative here (negative values are
            // possible too, so handle the sign generically).
            long long x = dist_[i];
            if (x < 0) {
                outBuf[outLen++] = '-';
                x = -x;
            }
            char tmp[24];
            int tl = 0;
            do {
                tmp[tl++] = (char)('0' + (int)(x % 10));
                x /= 10;
            } while (x > 0);
            while (tl > 0) {
                outBuf[outLen++] = tmp[--tl];
                if (outLen == (int)sizeof(outBuf)) {
                    fwrite(outBuf, 1, outLen, stdout);
                    outLen = 0;
                }
            }
            outBuf[outLen++] = '\n';
        }
        if (outLen >= (int)sizeof(outBuf) - 32) {
            fwrite(outBuf, 1, outLen, stdout);
            outLen = 0;
        }
    }
    if (outLen > 0) fwrite(outBuf, 1, outLen, stdout);
    return 0;
}
