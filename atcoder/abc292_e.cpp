#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int>> adj(N);
    vector<vector<char>> has(N, vector<char>(N, 0));
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        adj[u].push_back(v);
        has[u][v] = 1;
    }
    long long ans = 0;
    vector<char> vis(N);
    vector<int> q(N);
    for (int s = 0; s < N; s++) {
        fill(vis.begin(), vis.end(), 0);
        int head = 0, tail = 0;
        q[tail++] = s;
        vis[s] = 1;
        while (head < tail) {
            int u = q[head++];
            for (int v : adj[u]) {
                if (!vis[v]) { vis[v] = 1; q[tail++] = v; }
            }
        }
        int reach = tail - 1;          /* excluding s itself */
        int dir = 0;
        for (int v = 0; v < N; v++) if (has[s][v]) dir++;
        ans += (long long)(reach - dir);
    }
    printf("%lld\n", ans);
    return 0;
}
