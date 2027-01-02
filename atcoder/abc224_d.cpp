#include <bits/stdc++.h>
using namespace std;

// 8-puzzle on a 9-vertex graph: BFS over placements, state encoded in base 9.

int main() {
    int M;
    if (scanf("%d", &M) != 1) return 0;
    vector<int> adj[9];
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        u--; v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int pos[9];                     // pos[v] = piece at vertex v (0 = empty)
    for (int v = 0; v < 9; v++) pos[v] = 0;
    for (int j = 1; j <= 8; j++) {
        int p;
        scanf("%d", &p);
        pos[p - 1] = j;
    }
    int pw[9];
    pw[0] = 1;
    for (int i = 1; i < 9; i++) pw[i] = pw[i - 1] * 9;
    int start = 0;
    for (int v = 0; v < 9; v++) start += pos[v] * pw[v];
    int goal = 0;
    for (int j = 1; j <= 8; j++) goal += j * pw[j - 1];
    unordered_map<int, int> dist;
    dist.reserve(400000);
    deque<int> q;
    dist[start] = 0;
    q.push_back(start);
    int res = -1;
    while (!q.empty()) {
        int cur = q.front();
        q.pop_front();
        int d = dist[cur];
        if (cur == goal) { res = d; break; }
        int dig[9];
        int t = cur;
        for (int v = 0; v < 9; v++) { dig[v] = t % 9; t /= 9; }
        int e = -1;
        for (int v = 0; v < 9; v++) if (dig[v] == 0) { e = v; break; }
        for (size_t k = 0; k < adj[e].size(); k++) {
            int w = adj[e][k];
            int nxt = cur + (dig[w]) * (pw[e] - pw[w]);
            if (dist.find(nxt) == dist.end()) {
                dist[nxt] = d + 1;
                q.push_back(nxt);
            }
        }
    }
    printf("%d\n", res);
    return 0;
}
