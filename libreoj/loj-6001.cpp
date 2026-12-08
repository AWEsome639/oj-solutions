// LOJ #6001 -- "Space Flight Plan" (Network Flow 24 Problems)
// API id = displayId = 6001 ; submitter Andrew_Oscar has never submitted it.
// Tags: Special Judge / network flow / min cut / maximum weight closure
// Limits: 1000 ms, 256 MiB, no file IO (judgeInfo has no isFileIO), m,n <= 50.
//
// ---------------------------------------------------------------------------
// 1. MODEL
// ---------------------------------------------------------------------------
// Choose a subset X of experiments (revenue p_j each) and a subset Y of
// instruments (cost c_k each) such that every chosen experiment's required
// instruments are all in Y:   Y  is a superset of  U_{j in X} R_j .
// Net = sum_{j in X} p_j - sum_{k in Y} c_k .
// Since instruments cost money and give nothing, the optimal Y is exactly
// U_{j in X} R_j (taking extra instruments only lowers the net). So
//   answer = max over X of ( sum_{j in X} p_j - sum_{k in U_{j in X} R_j} c_k ).
// This is the classic MAXIMUM WEIGHT CLOSURE problem on the bipartite
// implication graph  experiment j -> instrument k (k in R_j).
//
// ---------------------------------------------------------------------------
// 2. CONSTRUCTION (min cut)
// ---------------------------------------------------------------------------
// Nodes: S, E_1..E_m, I_1..I_n, T.
//   edge S  -> E_j  with capacity p_j      (revenue)
//   edge E_j -> I_k with capacity INF      (hard implication, k in R_j)
//   edge I_k -> T   with capacity c_k      (cost)
// INF is chosen as (sum p + sum c + 1) > sum p, so a min cut never cuts an
// implication edge (see the bound below).
//
// For a cut (A contains S, B contains T) let X = { j : E_j in A },
// Y = { k : I_k in A }. Its capacity is
//   cap = sum_{j not in X} p_j  +  sum_{k in Y} c_k  +  INF * (#crossed impl.)
// If no implication edge is crossed then (E_j in A => R_j subset of A), i.e.
// Y  is a superset of U_{j in X} R_j, and
//   cap = sum p - ( sum_{j in X} p_j - sum_{k in Y} c_k ) = sum p - net(X,Y).
// Hence for every closure-feasible cut, minimizing cap == maximizing net.
// Conversely a cut that crosses one implication edge has cap >= INF > sum p,
// while the cut A = {S} alone has cap = sum p; so no min cut crosses one.
//   =>  min cut capacity = sum p - max net,  and  max net is the answer.
// The S-side of the residual graph after max flow is a minimum cut (closest to
// S), so X = reachable experiments, Y = reachable instruments, and it is a
// valid closure (INF edges are never saturated), giving net = sum p - flow.
//
// ---------------------------------------------------------------------------
// 3. COMPLEXITY
// ---------------------------------------------------------------------------
// V <= 52, E <= 2500 (+ reverse). Dinic on unit-ish small graphs: the bound
// O(V^2 * E) is ~7e6, actual work is a handful of BFS/DFS phases; well under
// the 1 s limit. Memory is a few hundred KB.
//
// ---------------------------------------------------------------------------
// 4. INPUT PARSING (this is the only real trap of the problem)
// ---------------------------------------------------------------------------
// Line 1: m n.  Next m lines: p_j followed by an UNSPECIFIED number of
// instrument ids (the line ends after the last id). Last: n costs.
// A flat "cin >> x" scan cannot tell where R_j ends and p_{j+1} begins, so the
// input is split by lines first and each of the m experiment lines is parsed
// separately. Every non-digit character is a separator, so a trailing '\r'
// (CRLF data) or extra blanks are harmless.
//
// ---------------------------------------------------------------------------
// 5. OVERFLOW / EDGE CASES
// ---------------------------------------------------------------------------
// p_j, c_k are read into long long; capacities <= 50*1e9 + 50*1e9 ~ 1e11,
// flow <= sum p ~ 5e10, so long long never overflows. Empty set is allowed
// (net >= 0 always because "select nothing" is legal), so the output is always
// exactly 3 lines; the first two may be empty. Never freopen (no file IO).
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// ------------------------------- Dinic -------------------------------------
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    int n;
    vector<vector<Edge> > g;
    vector<int> level, it;
    static const ll BIG = (ll)1e18;      // any value >= total flow works here

    explicit Dinic(int n_) : n(n_), g(n_), level(n_), it(n_) {}

    void addEdge(int u, int v, ll c) {
        Edge a; a.to = v; a.rev = (int)g[v].size(); a.cap = c; g[u].push_back(a);
        Edge b; b.to = u; b.rev = (int)g[u].size() - 1; b.cap = 0; g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); ++i) {
                const Edge &e = g[u][i];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            ll d;
            while ((d = dfs(s, t, BIG)) > 0) flow += d;
        }
        return flow;
    }
};

// Parse every integer inside a line; any non-digit is a separator.
static void parseInts(const string &s, vector<ll> &out) {
    size_t i = 0, len = s.size();
    while (i < len) {
        while (i < len && (s[i] < '0' || s[i] > '9')) ++i;
        if (i >= len) break;
        ll v = 0;
        while (i < len && s[i] >= '0' && s[i] <= '9') {
            v = v * 10 + (ll)(s[i] - '0');
            ++i;
        }
        out.push_back(v);
    }
}

int main() {
    vector<string> raw;
    string s;
    while (getline(cin, s)) raw.push_back(s);

    // Keep only the lines that actually carry numbers (skips blank lines).
    vector<vector<ll> > lines;
    for (size_t i = 0; i < raw.size(); ++i) {
        vector<ll> v;
        parseInts(raw[i], v);
        if (!v.empty()) lines.push_back(v);
    }
    if (lines.empty() || lines[0].size() < 2) return 0;

    int m = (int)lines[0][0];
    int n = (int)lines[0][1];
    if (m < 0) m = 0;
    if (n < 0) n = 0;

    vector<ll> p((size_t)m, 0);
    vector<vector<int> > req((size_t)m);

    // Gap between consecutive experiment lines is 1 in valid data; keep it as a
    // variable only so a stray empty line cannot shift the mapping. Because
    // empty lines were already dropped, index of experiment j is 1 + j.
    for (int j = 0; j < m; ++j) {
        size_t idx = (size_t)1 + (size_t)j;
        if (idx >= lines.size()) break;               // cannot happen on valid input
        const vector<ll> &v = lines[idx];
        p[(size_t)j] = v[0];
        for (size_t t = 1; t < v.size(); ++t) {
            ll idv = v[t];
            if (idv >= 1 && idv <= (ll)n) req[(size_t)j].push_back((int)(idv - 1));
        }
    }

    // Costs: first n numbers found on the lines after the m experiment lines.
    vector<ll> cost((size_t)n, 0);
    {
        int got = 0;
        for (size_t idx = (size_t)1 + (size_t)m; idx < lines.size() && got < n; ++idx) {
            const vector<ll> &v = lines[idx];
            for (size_t t = 0; t < v.size() && got < n; ++t) cost[(size_t)got++] = v[t];
        }
        // Defensive path for data whose costs were appended to the last
        // experiment line instead of starting a new line. Never used when the
        // statement's line structure holds.
        if (got < n && m > 0 && (size_t)m < lines.size()) {
            const vector<ll> &v = lines[(size_t)m];
            int need = n - got;
            if ((int)v.size() >= need + 1) {
                size_t first = v.size() - (size_t)need;
                for (size_t t = first; t < v.size(); ++t) cost[(size_t)got++] = v[t];
                // Re-parse that experiment line without the borrowed tail.
                vector<int> keep;
                for (size_t t = 1; t < first; ++t) {
                    ll idv = v[t];
                    if (idv >= 1 && idv <= (ll)n) keep.push_back((int)(idv - 1));
                }
                req[(size_t)m - 1] = keep;
                p[(size_t)m - 1] = v[0];
            }
        }
    }

    // ---------------------- build the flow network -------------------------
    ll sumP = 0, sumC = 0;
    for (int j = 0; j < m; ++j) sumP += p[(size_t)j];
    for (int k = 0; k < n; ++k) sumC += cost[(size_t)k];
    ll INF = sumP + sumC + 1;               // strictly > sumP => never in a min cut

    int S = 0, T = 1;
    int offE = 2, offI = 2 + m;
    Dinic din(2 + m + n);
    for (int j = 0; j < m; ++j) din.addEdge(S, offE + j, p[(size_t)j]);
    for (int j = 0; j < m; ++j)
        for (size_t t = 0; t < req[(size_t)j].size(); ++t)
            din.addEdge(offE + j, offI + req[(size_t)j][t], INF);
    for (int k = 0; k < n; ++k) din.addEdge(offI + k, T, cost[(size_t)k]);

    ll flow = din.maxflow(S, T);
    ll best = sumP - flow;

    // ---------------------- S-side of the residual graph -------------------
    vector<char> vis((size_t)din.n, 0);
    {
        queue<int> q;
        vis[S] = 1;
        q.push(S);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < din.g[u].size(); ++i) {
                const Dinic::Edge &e = din.g[u][i];
                if (e.cap > 0 && !vis[e.to]) { vis[e.to] = 1; q.push(e.to); }
            }
        }
    }

    // ------------------------------- output --------------------------------
    string lineExp, lineIns;
    for (int j = 0; j < m; ++j) {
        if (!vis[offE + j]) continue;
        if (!lineExp.empty()) lineExp += ' ';
        lineExp += to_string(j + 1);
    }
    for (int k = 0; k < n; ++k) {
        if (!vis[offI + k]) continue;
        if (!lineIns.empty()) lineIns += ' ';
        lineIns += to_string(k + 1);
    }
    cout << lineExp << "\n" << lineIns << "\n" << best << "\n";
    return 0;
}
