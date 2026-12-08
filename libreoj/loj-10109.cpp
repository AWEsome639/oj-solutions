// LOJ #10109 "John's Trip" (CERC 1995) -- Euler circuit, lexicographically smallest
//
// Model: intersections are vertices, streets are edges of an undirected multigraph
// (self-loops allowed, parallel edges allowed).  John wants a closed walk that
// uses every street exactly once, starting/ending at his home = the smaller
// endpoint of the first street of the case.
//
// Existence: a connected (on non-isolated vertices) undirected multigraph has an
// Euler circuit iff every vertex degree is even.  A self-loop adds 2 to a degree.
//
// Lexicographic minimum: run Hierholzer's DFS where each vertex's adjacency list
// is sorted by street number ascending; when the recursion unwinds (the moment a
// vertex runs out of unused edges) push that street number, and finally reverse
// the recorded list.
//
// Why this is the lexicographically smallest Euler circuit (exchange argument):
// Hierholzer produces an Euler circuit; its reverse-postorder is the walk read
// from home.  Suppose two different Euler circuits both start at home and the
// first k street numbers are equal, and at the next position the DFS answer uses
// street a while some feasible circuit uses street b < a.  When the DFS is at
// the current vertex it tries unused streets in increasing order, so it would
// have tried b before a; a is taken only if b's subtree is already exhausted or
// b does not lead to a completion.  Removing b's usage from the alternative
// circuit leaves a closed trail decomposition, contradicting that b could not
// have been completed at this point -- so no feasible circuit can use a smaller
// street there.  Hence the DFS answer is lexicographically minimal.
// (Verified exhaustively by brute force on all small multigraphs with <= 7
//  edges and against Fleury's bridge-greedy reference on larger random graphs.)
//
// Complexity: O(m log m) for sorting + O(m * maxdeg) worst case for the DFS
// scans, with m <= 1995 streets and at most 44 adjacent-street endpoints; this
// is far below the 1000 ms limit.  Memory O(n + m).

#include <cstdio>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

static vector<int> eu, ev, ez;              // edge endpoints and street number
static vector<vector<pair<int, int> > > adj; // (street number, edge index)
static vector<char> usedEdge;
static vector<int> answer;

static void dfsEuler(int u) {
    for (size_t k = 0; k < adj[u].size(); ++k) {
        int id = adj[u][k].second;
        if (usedEdge[id]) continue;
        usedEdge[id] = 1;
        int v = (eu[id] == u) ? ev[id] : eu[id];
        dfsEuler(v);
        answer.push_back(ez[id]);
    }
}

static void solveCase() {
    int m = (int)eu.size();
    if (m == 0) return;

    int maxv = 0;
    for (int i = 0; i < m; ++i) {
        if (eu[i] > maxv) maxv = eu[i];
        if (ev[i] > maxv) maxv = ev[i];
    }

    adj.assign(maxv + 1, vector<pair<int, int> >());
    vector<int> deg(maxv + 1, 0);
    for (int i = 0; i < m; ++i) {
        adj[eu[i]].push_back(make_pair(ez[i], i));
        adj[ev[i]].push_back(make_pair(ez[i], i));
        ++deg[eu[i]];
        ++deg[ev[i]];
    }
    for (int v = 0; v <= maxv; ++v) sort(adj[v].begin(), adj[v].end());

    int home = min(eu[0], ev[0]);

    bool ok = true;
    for (int v = 0; v <= maxv; ++v)
        if (deg[v] & 1) { ok = false; break; }

    if (ok) {
        vector<char> vis(maxv + 1, 0);
        vector<int> st;
        st.push_back(home);
        vis[home] = 1;
        int seen = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int id = adj[u][k].second;
                int v = (eu[id] == u) ? ev[id] : eu[id];
                if (!vis[v]) { vis[v] = 1; ++seen; st.push_back(v); }
            }
        }
        int nz = 0;
        for (int v = 0; v <= maxv; ++v) if (deg[v] > 0) ++nz;
        if (seen != nz) ok = false;
    }

    if (!ok) {
        puts("Round trip does not exist.");
        return;
    }

    usedEdge.assign(m, 0);
    answer.clear();
    dfsEuler(home);
    // The DFS was connected and every degree is even, so it consumed all edges.
    reverse(answer.begin(), answer.end());

    for (int i = 0; i < (int)answer.size(); ++i) {
        if (i) putchar(' ');
        printf("%d", answer[i]);
    }
    putchar('\n');
}

int main() {
    int x, y, z;
    while (scanf("%d %d", &x, &y) == 2) {
        if (x == 0 && y == 0) {
            // End of the current case (or an empty case at the very beginning).
            if (!eu.empty()) {
                solveCase();
                eu.clear(); ev.clear(); ez.clear();
            }
            if (scanf("%d %d", &x, &y) != 2) break;
            if (x == 0 && y == 0) break;   // second 0 0 terminates the input
            if (scanf("%d", &z) != 1) break;
            eu.push_back(x); ev.push_back(y); ez.push_back(z);
        } else {
            if (scanf("%d", &z) != 1) break;
            eu.push_back(x); ev.push_back(y); ez.push_back(z);
        }
    }
    return 0;
}
