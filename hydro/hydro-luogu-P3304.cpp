// Hydro: luogu#P3304  [SDOI2013] Diameter   (C++14, standard I/O only)
//
// Problem.  A weighted tree (2 <= n <= 2e5, 1 <= c <= 1e9) is given.
// Output
//   line 1: D, the tree diameter (longest simple path),
//   line 2: the number of edges that lie on EVERY diameter.
//
// ---------------------------------------------------------------- idea ----
// (1) One diameter path.
//     All weights are positive, so the two-sweep argument is valid: from any
//     vertex go to a farthest vertex s; the farthest vertex t from s is a
//     diameter endpoint and dist(s,t) = D.  Both sweeps are iterative DFS
//     with explicit stacks -- a 2e5-vertex chain would blow a recursive one.
//     Let the found diameter be p[0]=s, p[1], ..., p[k]=t and let
//     pref[i] = dist(p[0], p[i]).
//
// (2) When does one edge lie on all diameters?
//     Delete a path edge e_i = (p[i-1], p[i]).  The tree splits into
//         A_i = {p[0..i-1]} together with the subtrees hanging off them,
//         B_i = everything else.
//     A path avoids e_i iff it stays completely inside A_i or inside B_i.
//     So
//         e_i is on every diameter  <=>  diam(A_i) < D  and  diam(B_i) < D.
//
// (3) Computing diam(A_i), diam(B_i) in O(1) per step.
//     For each path vertex p[i] let h[i] be the maximum distance from p[i]
//     into subtrees that use no path edge (0 if there is none).  For a <= b
//         F(a,b) = (pref[b] - pref[a]) + h[a] + h[b].
//     For a < b this is the length of a real path (deepest vertex hanging at
//     p[a]  ->  deepest vertex hanging at p[b]), while F(a,a) = 2*h[a] bounds
//     every path that lies inside the single hanging component at p[a].
//     Hence every path of A_{i+1} has length <= U[i] := max_{a<=b<=i} F(a,b).
//     Moreover U[i] <= D:
//         dist(p[0], deepest at p[a]) = pref[a] + h[a] <= D,
//         dist(p[k], deepest at p[a]) = (D-pref[a]) + h[a] <= D,
//     so h[a] <= pref[a], h[a] <= D-pref[a] and 2*h[a] <= D.
//     If U[i] = D then either some a<b already realises a diameter, or the
//     maximum comes from a=b with 2*h[a]=D; then h[a]=D/2 and the two
//     inequalities above force pref[a]=D/2, so (deepest at p[a]) -> p[0] is
//     a real path of length h[a]+pref[a] = D.  Either way a real diameter
//     of A_{i+1} has length D.  Therefore
//         U[i] < D   <=>   diam(A_{i+1}) < D,
//     which is exactly the test we need.  The recurrence is
//         M[i] = max(h[i]-pref[i], M[i-1])
//         U[i] = max(U[i-1], h[i]+pref[i]+M[i])
//     and symmetrically on the suffix side
//         N[i] = max(h[i]+pref[i], N[i+1])
//         V[i] = max(V[i+1], h[i]+N[i]-pref[i])
//     with V[i] < D <=> diam(B_i) < D.
//
// (4) Answer: count i in 1..k with U[i-1] < D and V[i] < D.
//
// All quantities are 64-bit: D can be (n-1)*1e9 ~ 2e14.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Edge {
    int to;
    int w;
};

// Iterative DFS rooted at src.  Returns the farthest vertex from src.
static int farthest(int n, const vector<vector<Edge> >& adj, int src,
                    vector<ll>& dist, vector<int>& par, vector<int>& parw) {
    dist.assign(n + 1, -1);
    par.assign(n + 1, 0);
    parw.assign(n + 1, 0);
    vector<int> st;
    st.reserve((size_t)n);
    dist[src] = 0;
    st.push_back(src);
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        for (size_t j = 0; j < adj[v].size(); ++j) {
            int u = adj[v][j].to;
            if (dist[u] == -1) {
                dist[u] = dist[v] + (ll)adj[v][j].w;
                par[u] = v;
                parw[u] = adj[v][j].w;
                st.push_back(u);
            }
        }
    }
    int best = 1;
    for (int v = 2; v <= n; ++v)
        if (dist[v] > dist[best]) best = v;
    return best;
}

// Core: given the tree, output the diameter and the number of edges lying on
// every diameter.  Kept separate from main so that a stress harness can call
// it directly (single source of truth for the tested algorithm).
static void compute(int n, const vector<vector<Edge> >& adj,
                    ll& outD, ll& outCnt) {
    if (n <= 1) {
        outD = 0;
        outCnt = 0;
        return;
    }
    vector<ll> dist;
    vector<int> par, parw;
    int s = farthest(n, adj, 1, dist, par, parw);
    int t = farthest(n, adj, s, dist, par, parw);
    ll D = dist[t];

    // Path p[0]=s ... p[k]=t from the parent pointers of the second sweep.
    vector<int> p;
    p.reserve((size_t)n);
    for (int v = t;; v = par[v]) {
        p.push_back(v);
        if (v == s) break;
    }
    reverse(p.begin(), p.end());
    int k = (int)p.size() - 1;

    vector<char> onpath(n + 1, 0);
    for (int i = 0; i <= k; ++i) onpath[p[i]] = 1;

    // h[i]: deepest distance from p[i] into off-path subtrees.
    vector<ll> h((size_t)k + 1, 0);
    {
        vector<int> sv, sp;
        vector<ll> sd;
        for (int i = 0; i <= k; ++i) {
            int v = p[i];
            ll best = 0;
            for (size_t j = 0; j < adj[v].size(); ++j) {
                int u = adj[v][j].to;
                if (onpath[u]) continue;
                sv.clear();
                sp.clear();
                sd.clear();
                sv.push_back(u);
                sp.push_back(v);
                sd.push_back((ll)adj[v][j].w);
                ll mx = 0;
                while (!sv.empty()) {
                    int x = sv.back();
                    sv.pop_back();
                    int px = sp.back();
                    sp.pop_back();
                    ll dx = sd.back();
                    sd.pop_back();
                    if (dx > mx) mx = dx;
                    for (size_t q = 0; q < adj[x].size(); ++q) {
                        int y = adj[x][q].to;
                        if (y == px) continue;
                        sv.push_back(y);
                        sp.push_back(x);
                        sd.push_back(dx + (ll)adj[x][q].w);
                    }
                }
                if (mx > best) best = mx;
            }
            h[i] = best;
        }
    }

    vector<ll> pref((size_t)k + 1, 0);
    for (int i = 1; i <= k; ++i)
        pref[i] = pref[i - 1] + (ll)parw[p[i]];  // par[p[i]] == p[i-1]

    // U[i] = upper bound of diam(A_{i+1});  V[i] = upper bound of diam(B_i).
    vector<ll> U((size_t)k + 1), V((size_t)k + 1);
    ll M = h[0] - pref[0];
    U[0] = 2 * h[0];
    for (int i = 1; i <= k; ++i) {
        ll cand = h[i] - pref[i];
        if (cand > M) M = cand;
        ll val = h[i] + pref[i] + M;
        U[i] = (val > U[i - 1]) ? val : U[i - 1];
    }
    ll N = h[k] + pref[k];
    V[k] = 2 * h[k];
    for (int i = k - 1; i >= 0; --i) {
        ll cand = h[i] + pref[i];
        if (cand > N) N = cand;
        ll val = h[i] + N - pref[i];
        V[i] = (val > V[i + 1]) ? val : V[i + 1];
    }

    ll cnt = 0;
    for (int i = 1; i <= k; ++i)
        if (U[i - 1] < D && V[i] < D) ++cnt;

    outD = D;
    outCnt = cnt;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<Edge> > adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b, c;
        if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
        Edge e1, e2;
        e1.to = b;
        e1.w = c;
        e2.to = a;
        e2.w = c;
        adj[a].push_back(e1);
        adj[b].push_back(e2);
    }
    ll D, cnt;
    compute(n, adj, D, cnt);
    printf("%lld\n%lld\n", D, cnt);
    return 0;
}
