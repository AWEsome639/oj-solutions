#include <bits/stdc++.h>
using namespace std;

// BZOJ P1242 / ZJU 1015  Fishing Net : chordal graph recognition.
// A graph is chordal iff MCS (maximum cardinality search) yields a perfect
// elimination ordering (PEO).  n <= 1000, so an O(n^2) dense MCS is enough.

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2) {
        if (n == 0 && m == 0) break;   // terminator used by the original ZOJ data (if any)
        if (n < 0) break;

        vector<vector<char> > adj(n + 1, vector<char>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) { a = b = 0; }
            if (a >= 1 && a <= n && b >= 1 && b <= n && a != b) {
                adj[a][b] = 1;
                adj[b][a] = 1;
            }
        }

        // ---- MCS: number the vertices n, n-1, ..., 1 ----
        vector<int> weight(n + 1, 0), order(n + 1, 0), pos(n + 1, 0);
        vector<char> done(n + 1, 0);
        for (int i = n; i >= 1; i--) {
            int best = -1, bv = 0;
            for (int v = 1; v <= n; v++) {
                if (!done[v] && weight[v] > best) { best = weight[v]; bv = v; }
            }
            done[bv] = 1;
            order[i] = bv;
            pos[bv] = i;
            for (int u = 1; u <= n; u++) {
                if (!done[u] && adj[bv][u]) weight[u]++;
            }
        }

        // ---- verify that order[1..n] is a PEO ----
        // For vertex v at position i let p be its neighbour with the smallest
        // position > i.  The order is a PEO iff every other later neighbour of
        // v is adjacent to p (induction from the end makes all N+(v) cliques).
        bool perfect = true;
        for (int i = 1; i <= n && perfect; i++) {
            int v = order[i];
            int p = 0, bp = n + 1;
            for (int u = 1; u <= n; u++) {
                if (adj[v][u] && pos[u] > i && pos[u] < bp) { bp = pos[u]; p = u; }
            }
            if (p == 0) continue;          // no later neighbour: v is last
            for (int u = 1; u <= n; u++) {
                if (u != p && adj[v][u] && pos[u] > i && !adj[p][u]) {
                    perfect = false;
                    break;
                }
            }
        }

        printf("%s\n", perfect ? "Perfect" : "Imperfect");
    }
    return 0;
}
