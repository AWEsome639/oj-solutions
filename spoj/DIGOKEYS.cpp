#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN], radj[MAXN];
int dist1[MAXN], distN[MAXN];

void bfs(int N, int start, vector<int> g[], int dist[]) {
    fill(dist + 1, dist + N + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        // 清空邻接表
        for (int i = 1; i <= N; ++i) {
            adj[i].clear();
            radj[i].clear();
        }
        // 读入图
        for (int i = 1; i <= N - 1; ++i) {
            int Mi;
            cin >> Mi;
            adj[i].reserve(Mi);
            for (int j = 0; j < Mi; ++j) {
                int v;
                cin >> v;
                adj[i].push_back(v);
                radj[v].push_back(i);
            }
        }

        // BFS from 1
        bfs(N, 1, adj, dist1);
        // BFS from N on reverse graph
        bfs(N, N, radj, distN);

        if (dist1[N] == -1) {
            cout << "-1\n\n";
            continue;
        }

        int d = dist1[N];
        vector<int> path;
        int cur = 1;
        path.push_back(cur);
        for (int step = 1; step < d; ++step) {
            int next = -1;
            for (int v : adj[cur]) {
                if (dist1[v] == step && dist1[v] + distN[v] == d) {
                    if (next == -1 || v < next) next = v;
                }
            }
            cur = next;
            path.push_back(cur);
        }

        cout << d << '\n';
        for (int i = 0; i < (int)path.size(); ++i) {
            cout << path[i];
            if (i + 1 < (int)path.size()) cout << ' ';
        }
        cout << "\n\n";
    }
    return 0;
}
