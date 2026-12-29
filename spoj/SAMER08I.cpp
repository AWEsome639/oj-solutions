#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, C;
    while (cin >> N >> C) {
        if (N == 0 && C == 0) break;
        vector<vector<int> > cityConf(N);
        for (int c = 0; c < C; c++) {
            int K; cin >> K;
            for (int j = 0; j < K; j++) {
                int v; cin >> v;
                cityConf[v].push_back(c);
            }
        }
        vector<pair<int,int> > edge(N);
        for (int i = 0; i < N; i++) {
            if (cityConf[i].size() == 1) edge[i] = make_pair(cityConf[i][0], cityConf[i][0]);
            else edge[i] = make_pair(cityConf[i][0], cityConf[i][1]);
        }
        int answer = -1;
        for (int i = 0; i < N && answer == -1; i++) {
            int ends[2]; int ne;
            if (edge[i].first == edge[i].second) { ends[0] = edge[i].first; ne = 1; }
            else { ends[0] = edge[i].first; ends[1] = edge[i].second; ne = 2; }
            for (int e = 0; e < ne && answer == -1; e++) {
                int start = ends[e];
                int target = (edge[i].first == edge[i].second) ? start : ends[1 - e];
                // remaining graph excluding edge i
                vector<int> deg(C, 0);
                vector<vector<int> > adj(C);
                int remainEdges = 0;
                for (int j = 0; j < N; j++) {
                    if (j == i) continue;
                    remainEdges++;
                    int a = edge[j].first, b = edge[j].second;
                    deg[a]++; deg[b]++;
                    adj[a].push_back(b); adj[b].push_back(a);
                }
                if (remainEdges == 0) { answer = i; break; }
                // connectivity over vertices with deg>0
                int src = -1;
                for (int v = 0; v < C; v++) if (deg[v] > 0) { src = v; break; }
                vector<char> vis(C, 0);
                vector<int> q; q.push_back(src); vis[src] = 1;
                for (size_t h = 0; h < q.size(); h++) {
                    int u = q[h];
                    for (size_t k = 0; k < adj[u].size(); k++) {
                        int v = adj[u][k];
                        if (!vis[v]) { vis[v] = 1; q.push_back(v); }
                    }
                }
                bool conn = true;
                for (int v = 0; v < C; v++) if (deg[v] > 0 && !vis[v]) { conn = false; break; }
                if (!conn) continue;
                vector<int> odd;
                for (int v = 0; v < C; v++) if (deg[v] % 2 == 1) odd.push_back(v);
                bool ok = false;
                if (odd.empty()) {
                    ok = (deg[target] > 0);
                } else if (odd.size() == 2) {
                    ok = (odd[0] == target || odd[1] == target);
                }
                (void)start;
                if (ok) { answer = i; break; }
            }
        }
        cout << answer << "\n";
    }
    return 0;
}
