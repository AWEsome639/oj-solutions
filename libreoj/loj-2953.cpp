// LOJ #2953 NOIP2018 Travel
// Task: a connected undirected graph with m = n-1 (tree) or m = n
// (unicyclic). Choose a start city and a walk that first-visits every city
// (move to an unvisited neighbour, or step back along the edge that first
// brought us to the current city). Record the city id each time a new city
// is reached. Minimise the recorded sequence lexicographically.
//
// Key observations (proof):
//  1. The edges used by a walk to first-visit a city form a spanning tree T
//     rooted at the start: n-1 edges, every vertex entered exactly once, so
//     these edges contain no cycle; the walk is exactly a DFS of T.
//  2. Conversely, every DFS preorder of every spanning tree is realisable.
//  3. For a fixed rooted tree, the smallest preorder is obtained by visiting
//     children in increasing label order: at the first point where two
//     orders differ, the smaller next child gives the smaller sequence.
//  4. Start city 1 is optimal: the first element of the sequence is the
//     start, and any start > 1 loses immediately.
//  5. In a unicyclic graph every spanning tree is obtained by deleting
//     exactly one cycle edge (bridges are mandatory). So enumerate every
//     cycle edge, delete it, run the greedy DFS, and keep the minimum.
//  Complexity: O(n log n + L*n) time with L = cycle length <= n, O(n) memory.
//  With n <= 5000 this is at most about 25 million DFS steps.

#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

static int n, m;
static vector<vector<int> > adj;
static vector<char> used;
static vector<int> cur, best;
static int banU = -1, banV = -1;

static bool is_banned(int u, int v) {
    return (u == banU && v == banV) || (u == banV && v == banU);
}

// Iterative preorder DFS, avoiding any deep recursion on 5000 vertices.
static void dfs_from(int root) {
    static vector<int> st;
    static vector<int> idx;
    cur.clear();
    for (int i = 1; i <= n; ++i) used[i] = 0;
    st.clear();
    idx.clear();
    st.push_back(root);
    idx.push_back(0);
    used[root] = 1;
    cur.push_back(root);
    while (!st.empty()) {
        int u = st.back();
        int &i = idx.back();
        if (i >= (int)adj[u].size()) {
            st.pop_back();
            idx.pop_back();
            continue;
        }
        int v = adj[u][i++];
        if (used[v]) continue;
        if (is_banned(u, v)) continue;
        used[v] = 1;
        cur.push_back(v);
        st.push_back(v);
        idx.push_back(0);
    }
}

int main() {
    // The statement names travel.in / travel.out.  Keep the freopen for the
    // judge; when travel.in is absent (local sample feeding via stdin), just
    // read standard input so the same binary can be tested directly.
    FILE *probe = fopen("travel.in", "r");
    if (probe != NULL) {
        fclose(probe);
        freopen("travel.in", "r", stdin);
        freopen("travel.out", "w", stdout);
    }

    if (scanf("%d %d", &n, &m) != 2) return 1;
    adj.assign(n + 1, vector<int>());
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 1;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) sort(adj[i].begin(), adj[i].end());

    used.assign(n + 1, 0);

    if (m == n - 1) {
        // Tree: the spanning tree is unique.
        dfs_from(1);
        best = cur;
    } else {
        // Unicyclic: peel leaves, the surviving vertices are the cycle.
        vector<int> deg(n + 1, 0);
        vector<char> on_cycle(n + 1, 1);
        for (int u = 1; u <= n; ++u) deg[u] = (int)adj[u].size();
        queue<int> q;
        for (int u = 1; u <= n; ++u)
            if (deg[u] == 1) q.push(u);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            on_cycle[u] = 0;
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (!on_cycle[v]) continue;
                if (--deg[v] == 1) q.push(v);
            }
        }
        vector<pair<int, int> > cyc;
        for (int u = 1; u <= n; ++u) {
            if (!on_cycle[u]) continue;
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (on_cycle[v] && u < v) cyc.push_back(make_pair(u, v));
            }
        }
        for (size_t e = 0; e < cyc.size(); ++e) {
            banU = cyc[e].first;
            banV = cyc[e].second;
            dfs_from(1);
            if (best.empty() || cur < best) best = cur;
        }
    }

    for (int i = 0; i < (int)best.size(); ++i) {
        if (i) putchar(' ');
        printf("%d", best[i]);
    }
    putchar('\n');
    return 0;
}
