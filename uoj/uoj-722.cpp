// UOJ #722 【JOISC2022】监狱
// Criterion (route from editorial, details derived independently, then brute-force verified):
//   If a schedule exists, one exists in which every prisoner, once it starts, walks
//   its whole path without stopping.  Hence a valid schedule is exactly a permutation
//   of prisoners with:
//     S_j on P_i  (j != i)  =>  j must move before i
//     T_j on P_i  (j != i)  =>  i must move before j
//   Answer = Yes  <=>  this digraph is a DAG.
// Graph size M can be 1.2e5 while every path may contain O(N) endpoints, so edges are
// built with binary-lifting auxiliary nodes (O(log N) pieces per path), then toposort.
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

static const int MAXN = 120005;

int N, M, K;
int dep_[MAXN], par_[MAXN];
int UP[18][MAXN];

vector<int> g_head, g_to, g_nxt;
int V;
vector<int> indeg_;
vector<int> astart_, adj_;
vector<int> que_;

static inline int IDO(int u, int k) { return M + u * K + k; }
static inline int IDN(int u, int k) { return M + N * K + u * K + k; }

static inline void addEdge(int u, int v) {
    g_to.push_back(v);
    g_nxt.push_back(g_head[u]);
    g_head[u] = (int)g_to.size() - 1;
}

static inline int jumpUp(int u, int d) {
    for (int k = 0; d; ++k, d >>= 1)
        if (d & 1) u = UP[k][u];
    return u;
}

static int lcaOf(int a, int b) {
    if (dep_[a] < dep_[b]) swap(a, b);
    a = jumpUp(a, dep_[a] - dep_[b]);
    if (a == b) return a;
    for (int k = K; k-- > 0;)
        if (UP[k][a] != UP[k][b]) { a = UP[k][a]; b = UP[k][b]; }
    return par_[a];
}

// add edges covering the chain x .. a  (a is an ancestor of x, a included)
// outMode: piece -> target   (all starts sitting on those vertices must precede target)
// !outMode: target -> piece  (target must precede all ends sitting on those vertices)
static void coverChain(int x, int a, int target, bool outMode) {
    int diff = dep_[x] - dep_[a] + 1;
    int cur = x;
    while (diff > 0) {
        int k = 31 - __builtin_clz((unsigned)diff);
        if (k > K - 1) k = K - 1;
        int id = outMode ? IDO(cur, k) : IDN(cur, k);
        if (outMode) addEdge(id, target);
        else         addEdge(target, id);
        cur = jumpUp(cur, 1 << k);
        diff -= (1 << k);
    }
}

int main() {
    int Q;
    {
        int c = getchar_unlocked();
        while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
        int sgn = 1, x = 0;
        if (c == '-') { sgn = -1; c = getchar_unlocked(); }
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
        Q = sgn * x;
    }
    while (Q-- > 0) {
        {
            int c = getchar_unlocked();
            while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
            int sgn = 1, x = 0;
            if (c == '-') { sgn = -1; c = getchar_unlocked(); }
            while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
            N = sgn * x;
        }
        // adjacency in CSR
        astart_.assign(N + 1, 0);
        {
            static int ea[MAXN], eb[MAXN];
            for (int i = 0; i < N - 1; ++i) {
                int a, b;
                int c = getchar_unlocked();
                while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
                a = 0;
                while (c >= '0' && c <= '9') { a = a * 10 + (c - '0'); c = getchar_unlocked(); }
                c = getchar_unlocked();
                while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
                b = 0;
                while (c >= '0' && c <= '9') { b = b * 10 + (c - '0'); c = getchar_unlocked(); }
                ea[i] = a - 1; eb[i] = b - 1;
                ++astart_[ea[i] + 1]; ++astart_[eb[i] + 1];
            }
            for (int i = 0; i < N; ++i) astart_[i + 1] += astart_[i];
            adj_.assign(astart_[N], 0);
            static int cur_[MAXN];
            for (int i = 0; i < N; ++i) cur_[i] = astart_[i];
            for (int i = 0; i < N - 1; ++i) {
                adj_[cur_[ea[i]]++] = eb[i];
                adj_[cur_[eb[i]]++] = ea[i];
            }
        }
        // BFS from 0 (iterative; chain of length 1.2e5 must not recurse)
        for (int i = 0; i < N; ++i) dep_[i] = -1;
        que_.assign(N, 0);
        {
            int qh = 0, qt = 0;
            que_[qt++] = 0; dep_[0] = 0; par_[0] = 0;
            while (qh < qt) {
                int u = que_[qh++];
                for (int i = astart_[u]; i < astart_[u + 1]; ++i) {
                    int v = adj_[i];
                    if (dep_[v] < 0) { dep_[v] = dep_[u] + 1; par_[v] = u; que_[qt++] = v; }
                }
            }
        }
        assert(N >= 1 && N < MAXN);
        K = 1;
        while ((1 << K) <= N) ++K;
        assert(K < 18);   // UP[18][*]
        for (int u = 0; u < N; ++u) UP[0][u] = par_[u];
        for (int k = 1; k < K; ++k)
            for (int u = 0; u < N; ++u) UP[k][u] = UP[k - 1][UP[k - 1][u]];

        // read prisoners
        {
            int c = getchar_unlocked();
            while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
            M = 0;
            while (c >= '0' && c <= '9') { M = M * 10 + (c - '0'); c = getchar_unlocked(); }
        }
        vector<int> S(M), T(M);
        for (int i = 0; i < M; ++i) {
            int a, b;
            int c = getchar_unlocked();
            while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
            a = 0;
            while (c >= '0' && c <= '9') { a = a * 10 + (c - '0'); c = getchar_unlocked(); }
            c = getchar_unlocked();
            while (c != '-' && (c < '0' || c > '9')) c = getchar_unlocked();
            b = 0;
            while (c >= '0' && c <= '9') { b = b * 10 + (c - '0'); c = getchar_unlocked(); }
            S[i] = a - 1; T[i] = b - 1;
        }
        assert(M >= 1 && M <= N);   // after M is actually read

        V = M + 2 * N * K;
        g_head.assign(V, -1);
        g_to.clear(); g_nxt.clear();
        g_to.reserve((size_t)N * K * 4 + (size_t)M * (K + 2) * 4 + 16);
        g_nxt.reserve(g_to.capacity());

        // start / end owner per vertex (unique by statement)
        vector<int> stOwner(N, -1), edOwner(N, -1);
        for (int i = 0; i < M; ++i) { stOwner[S[i]] = i; edOwner[T[i]] = i; }

        // leaves.  IDO-tree aggregates starts upward:  prisoner(S_v) -> node(v,0) -> ... -> piece
        //          IDN-tree dispatches ends downward:   piece -> node(v,0) -> prisoner(T_v)
        for (int v = 0; v < N; ++v) {
            if (stOwner[v] >= 0) addEdge(stOwner[v], IDO(v, 0));
            if (edOwner[v] >= 0) addEdge(IDN(v, 0), edOwner[v]);
        }
        // internal structure
        for (int u = 0; u < N; ++u) {
            for (int k = 1; k < K; ++k) {
                if (dep_[u] < (1 << k) - 1) break;
                int mid = UP[k - 1][u];
                addEdge(IDO(u, k - 1), IDO(u, k));
                addEdge(IDO(mid, k - 1), IDO(u, k));
                addEdge(IDN(u, k), IDN(u, k - 1));
                addEdge(IDN(u, k), IDN(mid, k - 1));
            }
        }
        // path constraints
        for (int i = 0; i < M; ++i) {
            int s = S[i], t = T[i];
            int L = lcaOf(s, t);
            // ---- out: X_v -> i for v in P_i \ {s}
            if (dep_[s] > dep_[L]) coverChain(par_[s], L, i, true);
            if (dep_[t] > dep_[L]) {
                int c = (s == L) ? jumpUp(t, dep_[t] - dep_[L] - 1) : L;
                coverChain(t, c, i, true);
            } else {
                coverChain(t, L, i, true);   // t == L, and s != L
            }
            // ---- in: i -> Y_v for v in P_i \ {t}
            if (dep_[t] > dep_[L]) coverChain(par_[t], L, i, false);
            if (dep_[s] > dep_[L]) {
                int c = (t == L) ? jumpUp(s, dep_[s] - dep_[L] - 1) : L;
                coverChain(s, c, i, false);
            } else {
                coverChain(s, L, i, false);  // s == L, and t != L
            }
        }

        // Kahn
        indeg_.assign(V, 0);
        for (int u = 0; u < V; ++u)
            for (int e = g_head[u]; e >= 0; e = g_nxt[e]) ++indeg_[g_to[e]];
        int qh = 0, qt = 0;
        que_.assign(V, 0);
        for (int u = 0; u < V; ++u) if (indeg_[u] == 0) que_[qt++] = u;
        int done = 0;
        while (qh < qt) {
            int u = que_[qh++]; ++done;
            for (int e = g_head[u]; e >= 0; e = g_nxt[e]) {
                int v = g_to[e];
                if (--indeg_[v] == 0) que_[qt++] = v;
            }
        }
        puts(done == V ? "Yes" : "No");
    }
    return 0;
}
