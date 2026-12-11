#include <cstdio>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> par(n + 1, 0);
    vector<vector<int> > ch(n + 1);
    for (int i = 2; i <= n; ++i) {
        scanf("%d", &par[i]);
        ch[par[i]].push_back(i);
    }
    vector<int> k(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &k[i]);
    vector<int> order;
    order.reserve(n);
    queue<int> q;
    q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int i = 0; i < (int)ch[u].size(); ++i) q.push(ch[u][i]);
    }
    vector<int> F(n + 1, 0), G(n + 1, 0);
    int ans = 0;
    for (int idx = n - 1; idx >= 0; --idx) {
        int u = order[idx];
        if (F[u] < k[u]) F[u] = k[u];
        if (G[u] == 0) {
            ++ans;
            if (G[u] < F[u]) G[u] = F[u];
        }
        if (u != 1) {
            int p = par[u];
            if (F[p] < F[u] - 1) F[p] = F[u] - 1;
            if (G[p] < G[u] - 1) G[p] = G[u] - 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}
