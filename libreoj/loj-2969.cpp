#include <bits/stdc++.h>
using namespace std;
int main() {
    int D, M, N;
    if (scanf("%d %d %d", &D, &M, &N) != 3) return 0;
    vector<vector<int>> out(D + 1);
    vector<int> indeg(D + 1, 0);
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        out[a].push_back(b);
        indeg[b]++;
    }
    vector<char> known(D + 1, 0);
    for (int i = 0; i < N; i++) {
        int s; scanf("%d", &s); known[s] = 1;
    }
    // Kahn topological order
    vector<int> indegTmp = indeg, topo;
    topo.reserve(D);
    queue<int> q;
    for (int i = 1; i <= D; i++) if (indegTmp[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : out[u]) if (--indegTmp[v] == 0) q.push(v);
    }
    int W = (D + 63) / 64;
    vector<vector<uint64_t>> reach(D + 1, vector<uint64_t>(W, 0));
    // reverse topological: reach[u] = {u} U union reach[v]
    for (int idx = (int)topo.size() - 1; idx >= 0; idx--) {
        int u = topo[idx];
        reach[u][(u - 1) >> 6] |= 1ULL << ((u - 1) & 63);
        for (int v : out[u]) {
            for (int w = 0; w < W; w++) reach[u][w] |= reach[v][w];
        }
    }
    vector<int> roots;
    for (int i = 1; i <= D; i++) if (indeg[i] == 0) roots.push_back(i);
    vector<uint64_t> definite(W, 0);
    for (int k = 1; k <= D; k++) {
        if (!known[k]) continue;
        int kb = (k - 1) >> 6;
        uint64_t km = 1ULL << ((k - 1) & 63);
        vector<uint64_t> inter(W, 0);
        bool first = true;
        for (int r : roots) {
            if (!(reach[r][kb] & km)) continue;
            if (first) { inter = reach[r]; first = false; }
            else for (int w = 0; w < W; w++) inter[w] &= reach[r][w];
        }
        if (!first) for (int w = 0; w < W; w++) definite[w] |= inter[w];
    }
    bool firstOut = true;
    for (int i = 1; i <= D; i++) {
        if ((definite[(i - 1) >> 6] >> ((i - 1) & 63)) & 1ULL) {
            if (!firstOut) putchar(' ');
            printf("%d", i);
            firstOut = false;
        }
    }
    putchar('\n');
    return 0;
}
