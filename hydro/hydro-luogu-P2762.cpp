// luogu#P2762 / Hydro ID 6796  "Space flight plan"
// Classic max-weight closure  ->  min cut.
//
// Model:
//   source S -> experiment j   capacity p_j   (money earned by doing j)
//   experiment j -> instrument i (if j needs i) capacity INF
//   instrument i -> sink T     capacity c_i   (money spent to buy i)
// Any finite s-t cut (A, B) with S in A, T in B corresponds to a choice:
//   exp j chosen  <=>  j in A,  instrument i bought <=> i in A.
// Because the INF edge punishes choosing j while not buying a required i,
// the cut cost equals  (sum of p_j for unchosen j) + (sum of c_i for bought i)
//                     = sumP - (profit of the choice).
// Hence max profit = sumP - maxflow, and the chosen objects are exactly the
// vertices reachable from S in the residual graph (A side of the min cut).
//
// Constraints: 1 <= n,m <= 50 ; 1 <= c,p < 2^31  => sums need 64-bit.
// Complexity: Dinic on <=102 vertices, <=2600 edges, O(V^2 E) worst case,
//             trivially fast here (values up to ~1e11).

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int to;
    ll cap;
    int rev;
};

struct Dinic {
    int n;
    vector<vector<Edge> > g;
    vector<int> level, it;

    explicit Dinic(int n) : n(n), g(n), level(n), it(n) {}

    void addEdge(int u, int v, ll cap) {
        Edge a = {v, cap, (int)g[v].size()};
        Edge b = {u, 0, (int)g[u].size()};
        g[u].push_back(a);
        g[v].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t k = 0; k < g[u].size(); ++k) {
                const Edge &e = g[u][k];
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
        for (int &k = it[u]; k < (int)g[u].size(); ++k) {
            Edge &e = g[u][k];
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
            ll f;
            while ((f = dfs(s, t, LLONG_MAX)) > 0) flow += f;
        }
        return flow;
    }

    // Vertices on the source side of the minimum cut.
    vector<char> minCutSide(int s) const {
        vector<char> vis(n, 0);
        queue<int> q;
        vis[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (size_t k = 0; k < g[u].size(); ++k) {
                const Edge &e = g[u][k];
                if (e.cap > 0 && !vis[e.to]) {
                    vis[e.to] = 1;
                    q.push(e.to);
                }
            }
        }
        return vis;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    string line;
    if (!getline(cin, line)) return 0;
    {
        istringstream iss(line);
        int m, n;
        if (!(iss >> m >> n)) return 0;

        vector<string> body;
        int needed = m;
        while (needed > 0 && getline(cin, line)) {
            // strip CR (the official data was generated on Windows)
            while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
                line.pop_back();
            if (line.empty()) continue;
            body.push_back(line);
            --needed;
        }

        vector<ll> p(m + 1, 0);
        vector<vector<int> > need(m + 1);
        for (int j = 1; j <= m && j <= (int)body.size(); ++j) {
            istringstream is(body[j - 1]);
            is >> p[j];
            int inst;
            while (is >> inst) need[j].push_back(inst);
        }

        vector<ll> c(n + 1, 0);
        {
            int got = 0;
            while (got < n && getline(cin, line)) {
                istringstream is(line);
                ll val;
                while (got < n && (is >> val)) {
                    c[got + 1] = val;
                    ++got;
                }
            }
        }

        ll sumP = 0, sumC = 0;
        for (int j = 1; j <= m; ++j) sumP += p[j];
        for (int i = 1; i <= n; ++i) sumC += c[i];
        const ll INF = sumP + sumC + 1;

        int S = 0, T = m + n + 1;
        Dinic din(m + n + 2);
        for (int j = 1; j <= m; ++j) {
            din.addEdge(S, j, p[j]);
            for (size_t k = 0; k < need[j].size(); ++k) {
                int i = need[j][k];
                if (i >= 1 && i <= n) din.addEdge(j, m + i, INF);
            }
        }
        for (int i = 1; i <= n; ++i) din.addEdge(m + i, T, c[i]);

        ll cut = din.maxflow(S, T);
        ll profit = sumP - cut;

        vector<char> side = din.minCutSide(S);
        vector<int> exps, insts;
        for (int j = 1; j <= m; ++j)
            if (side[j]) exps.push_back(j);
        for (int i = 1; i <= n; ++i)
            if (side[m + i]) insts.push_back(i);

        for (size_t k = 0; k < exps.size(); ++k)
            cout << (k ? " " : "") << exps[k];
        cout << "\n";
        for (size_t k = 0; k < insts.size(); ++k)
            cout << (k ? " " : "") << insts[k];
        cout << "\n";
        cout << profit << "\n";
    }
    return 0;
}
