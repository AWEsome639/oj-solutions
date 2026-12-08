/*
 * LibreOJ #2182 "SDOI2015"Treasure Hunt Game
 *
 * Tree with N nodes (N-1 edges, edge weights up to 1e9). Initially no node
 * has treasure. M toggles: node t gains treasure if absent, loses it if
 * present. After every toggle print the length of the shortest closed walk
 * that starts at a freely chosen node, visits every treasure node, and
 * returns to the start. For 0 or 1 treasure nodes the answer is 0.
 *
 * ---------------------------------------------------------------------
 * Lemma 1: the answer equals twice the total weight of the minimal subtree
 * (Steiner tree) connecting the treasure nodes.
 * Proof: every edge of that subtree separates two treasure nodes somewhere,
 * so any closed walk covering all treasures must cross it at least once in
 * each direction, hence >= 2w. Walking the Euler tour of the subtree (each
 * edge down and up) achieves exactly 2 * weight. So answer = 2W.
 *
 * Lemma 2: let the treasure nodes sorted by DFS entry time (tin) be
 * s_1 < s_2 < ... < s_k in cyclic order. Then
 *     2W = dist(s_1,s_2) + dist(s_2,s_3) + ... + dist(s_k,s_1).
 * Proof: fix a tree edge e = (parent, v) with weight w. Let c be the number
 * of treasures inside subtree(v). e belongs to the Steiner tree iff
 * 0 < c < k. The treasure nodes of subtree(v) occupy a contiguous block in
 * the DFS order; hence in the cyclic sequence exactly two adjacent pairs
 * have one endpoint inside and one outside subtree(v). So the sum above
 * counts e exactly 2w times iff 0 < c < k, and 0 times otherwise. Summing
 * over all edges proves the identity.
 *
 * Therefore maintain the set S of treasure nodes ordered by tin and the
 * current value A = sum of dist between cyclically adjacent elements.
 * Inserting x between prev p and next q: A += dist(p,x)+dist(x,q)-dist(p,q).
 * Removing x: the same formula is subtracted. LCA binary lifting gives
 * dist(u,v) = dis[u]+dis[v]-2*dis[lca(u,v)] in O(log N).
 *
 * Subtasks (judgeInfo subtasks = null, split by data size):
 *   10%  N,M <= 100              -> exact, O((N+M) log N)
 *   20%  N,M <= 1000             -> exact
 *   15%  every node has degree<=2 (a chain) -> exact, iterative DFS avoids
 *        recursion depth 1e5
 *   100% N,M <= 100000, z <= 1e9 -> exact; 64-bit distances (max 2e14)
 *
 * Complexity: O((N + M) log N) time, O(N log N) memory.
 */
#include <cstdio>
#include <vector>
#include <set>
#include <utility>

using namespace std;

typedef long long ll;

static const int MAXN = 100005;
static const int LOG  = 18;      /* 2^17 > 1e5, 18 levels is enough */

int n, m;
vector<vector<pair<int, int> > > g;

int par[MAXN];
int dep[MAXN];
int tin[MAXN];
int inv[MAXN];
ll  dis[MAXN];
int up[LOG][MAXN];

/* LCA by binary lifting; assumes tin/preorder was built iteratively. */
int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        int t = u; u = v; v = t;
    }
    int d = dep[u] - dep[v];
    for (int j = 0; j < LOG; j++)
        if ((d >> j) & 1) u = up[j][u];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--)
        if (up[j][u] != up[j][v]) {
            u = up[j][u];
            v = up[j][v];
        }
    return up[0][u];
}

ll dist(int u, int v) {
    int w = lca(u, v);
    return dis[u] + dis[v] - 2LL * dis[w];
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    g.assign(n + 1, vector<pair<int, int> >());
    for (int i = 0; i < n - 1; i++) {
        int x, y, z;
        if (scanf("%d %d %d", &x, &y, &z) != 3) return 0;
        g[x].push_back(make_pair(y, z));
        g[y].push_back(make_pair(x, z));
    }

    /* Iterative DFS: parent, depth, root distance and DFS entry order (tin).
       Children of a node are pushed on the stack and the last pushed one is
       processed first, which is still a valid DFS preorder, so every
       subtree occupies one contiguous tin range. */
    vector<int> stk;
    stk.reserve(n);
    stk.push_back(1);
    par[1] = 0;
    dep[1] = 0;
    dis[1] = 0;
    int timer = 0;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        tin[u] = timer;
        inv[timer] = u;
        timer++;
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i].first;
            int w = g[u][i].second;
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            dis[v] = dis[u] + (ll)w;
            stk.push_back(v);
        }
    }

    for (int v = 0; v <= n; v++) up[0][v] = par[v];
    for (int j = 1; j < LOG; j++)
        for (int v = 0; v <= n; v++)
            up[j][v] = up[j - 1][up[j - 1][v]];

    set<int> s;                 /* tin values of treasure nodes, sorted */
    vector<char> on(n + 1, 0);
    ll ans = 0;

    for (int q = 0; q < m; q++) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        int tx = tin[x];

        if (on[x]) {
            /* Remove x: subtract the detour it caused. */
            set<int>::iterator it = s.find(tx);
            set<int>::iterator itn = it;
            ++itn;
            if (itn == s.end()) itn = s.begin();
            set<int>::iterator itp = (it == s.begin() ? s.end() : it);
            --itp;
            int pn = inv[*itp];
            int nn = inv[*itn];
            ans -= dist(pn, x) + dist(x, nn) - dist(pn, nn);
            s.erase(it);
            on[x] = 0;
        } else {
            /* Insert x between its cyclic neighbours. */
            if (!s.empty()) {
                set<int>::iterator it = s.lower_bound(tx);
                set<int>::iterator itn = (it == s.end() ? s.begin() : it);
                set<int>::iterator itp = (it == s.begin() ? s.end() : it);
                --itp;
                int pn = inv[*itp];
                int nn = inv[*itn];
                ans += dist(pn, x) + dist(x, nn) - dist(pn, nn);
            }
            s.insert(tx);
            on[x] = 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
