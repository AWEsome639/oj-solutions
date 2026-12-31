#include <cstdio>
#include <vector>
#include <set>

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    std::vector<std::set<int> > adj(N + 1);
    std::vector<int> deg(N + 1, 0);
    int iso = N;
    while (Q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (deg[u] == 0) --iso;
            if (deg[v] == 0) --iso;
            adj[u].insert(v);
            adj[v].insert(u);
            ++deg[u];
            ++deg[v];
        } else {
            int v;
            scanf("%d", &v);
            if (deg[v] > 0) {
                for (std::set<int>::iterator it = adj[v].begin(); it != adj[v].end(); ++it) {
                    int u = *it;
                    adj[u].erase(v);
                    --deg[u];
                    if (deg[u] == 0) ++iso;
                }
                adj[v].clear();
                deg[v] = 0;
                ++iso;
            }
        }
        printf("%d\n", iso);
    }
    return 0;
}
