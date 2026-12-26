#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> color(N + 1, -1);
    vector<int> comp(N + 1, -1);
    int compId = 0;
    vector<int> cnt0, cnt1;
    bool allBipartite = true;
    for (int i = 1; i <= N; i++) {
        if (color[i] != -1) continue;
        queue<int> q;
        q.push(i);
        color[i] = 0;
        comp[i] = compId;
        int c0 = 0, c1 = 0;
        c0++;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    comp[v] = compId;
                    if (color[v] == 0) c0++; else c1++;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    allBipartite = false;
                }
            }
        }
        cnt0.push_back(c0);
        cnt1.push_back(c1);
        compId++;
    }
    if (!allBipartite) {
        printf("0\n");
        return 0;
    }
    long long total = (long long)N * (N - 1) / 2 - M;
    long long bad = 0;
    for (int c = 0; c < compId; c++) {
        bad += (long long)cnt0[c] * (cnt0[c] - 1) / 2;
        bad += (long long)cnt1[c] * (cnt1[c] - 1) / 2;
    }
    printf("%lld\n", total - bad);
    return 0;
}
