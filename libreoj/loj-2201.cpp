#include <bits/stdc++.h>
using namespace std;

// Connected graph with M <= N: a tree or a single-cycle (pseudotree).
// For a pair (u,v) we take the simple path minimizing the minimum sum of
// squared perpendicular distances to a line. Tree paths use root prefix sums
// and LCA; on a pseudotree the two cycle arcs between the hanging roots are
// both evaluated and the better one is kept.

typedef long long ll;

const int MAXN = 100005;
const int LOG = 18;

int N, M, Q;
ll X[MAXN], Y[MAXN];

struct Agg {
    ll cnt, sx, sy, sxx, syy, sxy;
    Agg() : cnt(0), sx(0), sy(0), sxx(0), syy(0), sxy(0) {}
    Agg(ll c, ll a, ll b, ll c2, ll d2, ll e)
        : cnt(c), sx(a), sy(b), sxx(c2), syy(d2), sxy(e) {}
    Agg operator+(const Agg& o) const {
        return Agg(cnt + o.cnt, sx + o.sx, sy + o.sy,
                   sxx + o.sxx, syy + o.syy, sxy + o.sxy);
    }
    Agg operator-(const Agg& o) const {
        return Agg(cnt - o.cnt, sx - o.sx, sy - o.sy,
                   sxx - o.sxx, syy - o.syy, sxy - o.sxy);
    }
};

Agg pt[MAXN];

vector<int> adj[MAXN];

bool inCycle[MAXN];
bool treeOnlyFlag;

// tree LCA data
int dep[MAXN], up[LOG][MAXN];
Agg pref[MAXN];

void dfsTree(int u, int fa) {
    up[0][u] = fa;
    for (int k = 1; k < LOG; ++k)
        up[k][u] = up[k - 1][up[k - 1][u]];
    for (int v : adj[u]) {
        if (v == fa) continue;
        if (!treeOnlyFlag && inCycle[v]) continue;
        dep[v] = dep[u] + 1;
        pref[v] = pref[u] + pt[v];
        dfsTree(v, u);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int k = 0; k < LOG; ++k) if (diff >> k & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

Agg pathTree(int u, int v) {
    int w = lca(u, v);
    return pref[u] + pref[v] - pref[w] - pref[w] + pt[w];
}

// cycle detection
vector<int> cyc;
int posOnCycle[MAXN];
Agg cyclePref[MAXN];

// pseudotree hanging root
int rootCycle[MAXN];

double fit(const Agg& a) {
    if (a.cnt <= 1) return 0.0;
    double n = (double)a.cnt;
    double cx = (double)a.sx / n;
    double cy = (double)a.sy / n;
    double sxx = (double)a.sxx - (double)a.sx * a.sx / n;
    double syy = (double)a.syy - (double)a.sy * a.sy / n;
    double sxy = (double)a.sxy - (double)a.sx * a.sy / n;
    double v = sxx + syy;
    double d = (sxx - syy) * (sxx - syy) + 4.0 * sxy * sxy;
    if (d < 0) d = 0;
    double disc = sqrt(d);
    return (v - disc) / 2.0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M;
    for (int i = 1; i <= N; ++i) {
        cin >> X[i] >> Y[i];
        pt[i] = Agg(1, X[i], Y[i], X[i] * X[i], Y[i] * Y[i], X[i] * Y[i]);
    }
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    treeOnlyFlag = (M == N - 1);
    bool treeOnly = treeOnlyFlag;

    if (!treeOnly) {
        // peel leaves to find the cycle
        vector<int> deg(N + 1);
        queue<int> q;
        for (int i = 1; i <= N; ++i) {
            deg[i] = (int)adj[i].size();
            if (deg[i] == 1) q.push(i);
        }
        vector<bool> removed(N + 1, false);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            removed[u] = true;
            for (int v : adj[u]) {
                if (!removed[v]) {
                    if (--deg[v] == 1) q.push(v);
                }
            }
        }
        for (int i = 1; i <= N; ++i) inCycle[i] = !removed[i];

        // order cycle vertices
        int start = -1;
        for (int i = 1; i <= N; ++i) if (inCycle[i]) { start = i; break; }
        int cur = start, prev = -1;
        while (true) {
            cyc.push_back(cur);
            posOnCycle[cur] = (int)cyc.size() - 1;
            int nxt = -1;
            for (int v : adj[cur]) {
                if (inCycle[v] && v != prev) { nxt = v; break; }
            }
            prev = cur;
            cur = nxt;
            if (cur == start) break;
        }
        int L = (int)cyc.size();
        cyclePref[0] = Agg();
        for (int i = 0; i < L; ++i)
            cyclePref[i + 1] = cyclePref[i] + pt[cyc[i]];

        // DFS attached trees
        for (int c : cyc) {
            dep[c] = 1;
            pref[c] = pt[c];
            rootCycle[c] = c;
            dfsTree(c, 0);
        }
        for (int i = 1; i <= N; ++i) {
            if (!inCycle[i]) {
                // rootCycle propagated through DFS
            }
        }
        // propagate rootCycle: second pass implicitly done in DFS
    } else {
        dep[1] = 1;
        pref[1] = pt[1];
        dfsTree(1, 0);
    }

    // fill rootCycle for non-cycle nodes (bfs/dfs from cycle roots)
    if (!treeOnly) {
        queue<int> q;
        for (int c : cyc) q.push(c);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (rootCycle[v] == 0) {
                    rootCycle[v] = rootCycle[u];
                    q.push(v);
                }
            }
        }
    }

    cin >> Q;
    cout << fixed << setprecision(5);
    while (Q--) {
        int s, t;
        cin >> s >> t;
        if (treeOnly) {
            cout << fit(pathTree(s, t)) << '\n';
            continue;
        }
        int a = rootCycle[s], b = rootCycle[t];
        if (a == b) {
            cout << fit(pathTree(s, t)) << '\n';
            continue;
        }
        Agg Au = pref[s] - pref[up[0][a]]; // s ... a inclusive
        Agg Av = pref[t] - pref[up[0][b]];
        int ia = posOnCycle[a], ib = posOnCycle[b];
        Agg arc1;
        if (ia <= ib) arc1 = cyclePref[ib + 1] - cyclePref[ia];
        else arc1 = (cyclePref[(int)cyc.size()] - cyclePref[ia]) + cyclePref[ib + 1];
        Agg totalC = cyclePref[(int)cyc.size()];
        Agg arc2 = totalC - arc1 + pt[a] + pt[b];
        Agg p1 = Au + arc1 + Av - pt[a] - pt[b];
        Agg p2 = Au + arc2 + Av - pt[a] - pt[b];
        cout << min(fit(p1), fit(p2)) << '\n';
    }
    return 0;
}
