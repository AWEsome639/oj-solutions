#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M, K; scanf("%d %d %d", &N, &M, &K);
    vector<vector<int>> g(N);
    for (int i = 0; i < M; i++) { int a, b; scanf("%d %d", &a, &b); --a; --b; g[a].push_back(b); g[b].push_back(a); }
    vector<int> best(N, -1);
    priority_queue<pair<int,int>> pq;
    for (int i = 0; i < K; i++) { int p, h; scanf("%d %d", &p, &h); --p; if (h > best[p]) { best[p] = h; pq.push({h, p}); } }
    while (!pq.empty()) {
        auto [rem, v] = pq.top(); pq.pop();
        if (rem < best[v]) continue;
        if (rem == 0) continue;
        for (int u : g[v]) if (rem - 1 > best[u]) { best[u] = rem - 1; pq.push({rem - 1, u}); }
    }
    vector<int> ans;
    for (int i = 0; i < N; i++) if (best[i] >= 0) ans.push_back(i + 1);
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    if (ans.empty()) printf("\n");
    return 0;
}
