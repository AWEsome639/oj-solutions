// LOJ #2520 (API id 2520, displayId 2520) "FJOI2018" Solomon's Treasure
// Model: let a[i] = net turns of row i, b[j] = net turns of column j
// (left = +1, right = -1). Cell (i,j) becomes a[i] + b[j].
// Each gem gives a linear equation a[x] + b[y] = c.
// Build a bipartite graph: rows 1..n, columns n+1..n+m, each gem is an
// undirected edge with weight c; equation is pot[u] + pot[v] = c.
// Within each connected component, fixing one potential determines all
// the others by BFS (pot[v] = c - pot[u]); a conflict on any already
// visited node means the system is infeasible -> "No".
// Feasibility over integers equals feasibility over reals here, because
// the constraint matrix is the (totally unimodular) incidence matrix of a
// bipartite graph: a rational solution implies an integer one (all c are
// integers), so this test is exact.
// Complexity: O(n + m + k) time and memory per test case.
#include <cstdio>
#include <vector>
#include <utility>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m, k;
        if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
        vector<vector<pair<int, long long> > > adj(n + m + 1);
        for (int i = 0; i < k; ++i) {
            int x, y;
            long long c;
            scanf("%d %d %lld", &x, &y, &c);
            int u = x, v = n + y;
            adj[u].push_back(make_pair(v, c));
            adj[v].push_back(make_pair(u, c));
        }
        vector<char> vis(n + m + 1, 0);
        vector<long long> pot(n + m + 1, 0);
        bool ok = true;
        for (int s = 1; s <= n + m && ok; ++s) {
            if (vis[s]) continue;
            vis[s] = 1;
            pot[s] = 0;
            vector<int> st;
            st.push_back(s);
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (size_t e = 0; e < adj[u].size(); ++e) {
                    int v = adj[u][e].first;
                    long long c = adj[u][e].second;
                    long long want = c - pot[u];
                    if (!vis[v]) {
                        vis[v] = 1;
                        pot[v] = want;
                        st.push_back(v);
                    } else if (pot[v] != want) {
                        ok = false;
                        break;
                    }
                }
                if (!ok) break;
            }
        }
        puts(ok ? "Yes" : "No");
    }
    return 0;
}
