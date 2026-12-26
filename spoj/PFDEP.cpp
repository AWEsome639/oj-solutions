#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int> > adj(N + 1);
    vector<int> indeg(N + 1, 0);
    for (int r = 0; r < M; r++) {
        int t0, k;
        scanf("%d %d", &t0, &k);
        for (int i = 0; i < k; i++) {
            int dep;
            scanf("%d", &dep);
            adj[dep].push_back(t0);
            indeg[t0]++;
        }
    }
    priority_queue<int, vector<int>, greater<int> > pq;
    for (int i = 1; i <= N; i++) if (indeg[i] == 0) pq.push(i);
    string out;
    bool first = true;
    while (!pq.empty()) {
        int u = pq.top();
        pq.pop();
        if (!first) out.push_back(' ');
        first = false;
        out += to_string(u);
        for (size_t k = 0; k < adj[u].size(); k++) {
            int v = adj[u][k];
            if (--indeg[v] == 0) pq.push(v);
        }
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
