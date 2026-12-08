// LibreOJ 2146 -- "Sushi Restaurant" (SHOI 2017)
//
// PROBLEM (full statement in loj2146_statement.md)
//   There are n kinds of sushi (positions 1..n), position i has code a_i.
//   Kiana may repeatedly take a CONTIGUOUS segment of positions, one piece of
//   each position in it.  Every d[i][j] (i <= j) is added to her total
//   deliciousness exactly ONCE, no matter how many times it is produced; a
//   single take of [l,r] produces d[i][j] for every l <= i <= j <= r.
//   If she eats c > 0 kinds whose code is x, she pays m*x^2 + c*x in total
//   (the m*x^2 part is paid once per code x that occurs among the kinds eaten,
//   the c*x part once per kind, i.e. per position eaten).
//   Maximize (sum of produced d) - (total cost).  Output that maximum.
//
//   n <= 100, -500 <= d[i][j] <= 500, 1 <= a_i <= 1000, m in {0,1}
//   (the general code below works for any non-negative m).
//
// ---------------------------------------------------------------------------
// 0. From "plans" to "downward closed interval sets"
//
//   Let P be the set of intervals [i,j] (i <= j) whose d[i][j] has been
//   produced by at least one take, and let E be the set of positions that were
//   eaten at least once.
//
//   (a) If [i,j] in P then every sub-interval [i',j'] with i <= i' <= j' <= j
//       is in P: the take that produced d[i][j] was a segment containing
//       [i,j], hence it contains [i',j'] and produces d[i'][j'] too.
//       So P is DOWNWARD CLOSED under taking sub-intervals.
//   (b) Conversely, for ANY downward closed P, take each maximal interval of
//       P exactly once.  The union of all sub-intervals of those maximal
//       intervals is exactly P (every member of P lies inside a maximal one by
//       the ascending chain condition), so P is realizable.
//   (c) E = { i : [i,i] in P } and the produced d's are exactly P.
//   (d) Repeating a take never helps: d's are counted once and the cost is
//       paid per KIND eaten (not per take), so a plan is fully described by P.
//
//   Therefore the task is: choose a downward closed set P of intervals and
//   maximize
//        sum_{[i,j] in P} d[i][j]
//      - sum_{i : [i,i] in P} a_i                 (the c*x part)
//      - sum_{x in codes([i,i] in P)} m*x^2       (the m*x^2 part).
//
// ---------------------------------------------------------------------------
// 1. Maximum weight closure
//
//   Build a directed graph whose vertices are
//     - one vertex V(i,j) for every interval i <= j, with weight w(i,j),
//     - one vertex T(x) for every code x that occurs, with weight -m*x^2,
//   and whose arcs express "selecting the tail forces selecting the head":
//        V(i,j) -> V(i+1,j)   and   V(i,j) -> V(i,j-1)   (i < j)
//        V(i,i) -> T(a_i)
//   An arc V(i,j) -> V(i+1,j) says: to produce d[i][j] we took a segment
//   containing [i,j], so it also contains [i+1,j]; likewise for [i,j-1].
//   Taking both arcs repeatedly forces all sub-intervals, i.e. exactly the
//   closure condition (a).  Conversely every closed set is realizable by (b).
//
//   Weights:
//        w(i,j) = d[i][j]      for i < j,
//        w(i,i) = d[i][i] - a_i
//   (because eating position i costs a_i, the c*x part).
//   The code vertices carry -m*x^2 (paid once per code present).
//
//   A closed set may contain a code vertex without any sushi of that code;
//   that only adds a non-positive weight, so an optimum never does it (unless
//   forced, which is exactly when some position with that code is selected).
//   Hence "closed sets" and "feasible plans" have the same best value.
//
//   Standard reduction (project selection):
//        source S -> v  with capacity  w(v)   if w(v) >  0
//        v -> sink T    with capacity -w(v)   if w(v) <  0
//        u -> v         with capacity  INF    for every forcing arc
//   Then   max closure value = (sum of positive weights) - (min S-T cut)
//   = (sum of positive weights) - (max flow S->T).
//   Proof sketch: a finite cut (A, B), S in A, T in B, cannot cut an INF arc,
//   so A \ {S} is closed; its capacity is (positive weights left outside A)
//   + (negative weights inside A), i.e. total_positive - weight(A).  Hence
//   minimizing the cut maximizes weight(A).  INF is larger than the sum of all
//   absolute weights, so no optimal cut uses an INF arc.
//
//   The empty set is closed and gives value 0, therefore the answer is never
//   negative; the arithmetic below returns the exact maximum (>= 0) and does
//   not clamp anything.
//
// ---------------------------------------------------------------------------
// 2. Bounds and complexity
//
//   Vertices: n(n+1)/2 <= 5050 intervals + at most n <= 100 code vertices
//   + S,T  <=  5152.  Arcs: at most 2*5050 forcing arcs + 5050 source/sink
//   arcs + 100 code arcs  <=  ~20300 (each counted once; residual edges double
//   the storage but not the count of logical arcs).
//   Max flow value <= sum of positive weights <= 5050*500 = 2,525,000, so
//   long long is far more than enough and INF = 4e18 is safe.
//   Dinic on this graph runs in a few milliseconds for n = 100.
//
// ---------------------------------------------------------------------------
// 3. Edge cases deliberately covered
//
//   - All d negative: empty closure wins, answer 0 (no clamping involved).
//   - n = 1: answer = max(0, d[1][1] - a_1 - m*a_1^2).
//   - Two positions with the same code x: the m*x^2 term is paid ONCE, but
//     the a_i = x terms are paid once per position.
//   - m = 0: code vertices have weight 0 and are simply not created.
//   - Big values: a_i = 1000, m = 1 gives -1,000,000 for one code vertex.
//
// Input is read from standard input, output is one integer on one line.
// There is no file IO and no floating point arithmetic.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };
    vector<vector<Edge> > g;
    vector<int> level, it;

    explicit Dinic(int n) : g(n), level(n), it(n) {}

    void addEdge(int u, int v, ll c) {
        Edge a;
        a.to = v;
        a.rev = (int)g[v].size();
        a.cap = c;
        g[u].push_back(a);
        Edge b;
        b.to = u;
        b.rev = (int)g[u].size() - 1;
        b.cap = 0;
        g[v].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t k = 0; k < g[v].size(); ++k) {
                const Edge &e = g[v][k];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    ll dfs(int v, int t, ll f) {
        if (v == t) return f;
        for (int &k = it[v]; k < (int)g[v].size(); ++k) {
            Edge &e = g[v][k];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                ll got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) {
                    e.cap -= got;
                    g[e.to][e.rev].cap += got;
                    return got;
                }
            }
        }
        return 0;
    }

    ll maxFlow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            ll f;
            while ((f = dfs(s, t, (ll)4e18)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    int n;
    ll m;
    if (!(cin >> n >> m)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    // d[i][j] is stored for i <= j; the input gives row i with n-i+1 values.
    vector<vector<ll> > d(n, vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) cin >> d[i][j];

    // Assign vertex ids.  0 = source, 1 = sink.
    vector<vector<int> > id(n, vector<int>(n, -1));
    int nxt = 2;
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) id[i][j] = nxt++;

    // One vertex per distinct code, only when the m*x^2 term is non-zero.
    map<int, int> codeId;
    if (m != 0) {
        for (int i = 0; i < n; ++i) {
            if (codeId.find(a[i]) == codeId.end()) {
                codeId[a[i]] = nxt++;
            }
        }
    }

    Dinic din(nxt);
    const int S = 0, T = 1;
    const ll INF = (ll)4e18;
    ll totalPositive = 0;

    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j) {
            ll w = d[i][j];
            if (i == j) w -= a[i];              // c*x part: paid per position
            int v = id[i][j];
            if (w > 0) {
                din.addEdge(S, v, w);
                totalPositive += w;
            } else if (w < 0) {
                din.addEdge(v, T, -w);
            }
            // forcing arcs: an interval forces its two one-shorter sub-intervals
            if (i < j) {
                din.addEdge(v, id[i + 1][j], INF);
                din.addEdge(v, id[i][j - 1], INF);
            }
        }

    if (m != 0) {
        // code vertex weight = -m*x^2, and each eaten position forces its code
        for (map<int, int>::iterator it = codeId.begin(); it != codeId.end(); ++it) {
            ll x = it->first;
            ll w = -(m * x * x);
            if (w < 0) din.addEdge(it->second, T, -w);
        }
        for (int i = 0; i < n; ++i) {
            din.addEdge(id[i][i], codeId[a[i]], INF);
        }
    }

    ll answer = totalPositive - din.maxFlow(S, T);
    cout << answer << "\n";
    return 0;
}
