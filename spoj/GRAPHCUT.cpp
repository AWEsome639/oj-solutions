// GRAPHCUT
// Given graph and an edge subset S (first K edges), decide whether there exists
// a vertex subset X such that S is exactly the associated cut:
//   edge in S  -> endpoints are in opposite parts  (c[u] xor c[v] = 1)
//   edge not in S -> endpoints are in the same part (c[u] xor c[v] = 0)
// Check consistency of this XOR 2-coloring constraint graph.
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

int N, E, K;
vector<pair<int,int>> adj[505]; // (v, w) w=1 opposite, w=0 same
int color[505];

bool bfs(int s) {
    color[s] = 0;
    vector<int> q;
    q.push_back(s);
    for (size_t head = 0; head < q.size(); ++head) {
        int u = q[head];
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if (color[v] == -1) {
                color[v] = color[u] ^ w;
                q.push_back(v);
            } else if ((color[u] ^ color[v]) != w) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        scanf("%d %d %d", &N, &E, &K);
        for (int i = 1; i <= N; ++i) {
            adj[i].clear();
            color[i] = -1;
        }
        bool bad = false;
        for (int i = 0; i < E; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            int w = (i < K) ? 1 : 0;
            if (u == v) {
                if (w == 1) bad = true; // self-loop can never be a cut edge
                continue;
            }
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }
        if (!bad) {
            for (int i = 1; i <= N && !bad; ++i) {
                if (color[i] == -1) {
                    if (!bfs(i)) bad = true;
                }
            }
        }
        printf(bad ? "NO\n" : "YES\n");
    }
    return 0;
}
