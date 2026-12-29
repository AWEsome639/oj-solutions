#include <bits/stdc++.h>
using namespace std;
static const int INF = 1000000000;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int C;
    if (!(cin >> C)) return 0;
    while (C--) {
        int M, K;
        cin >> M >> K;
        vector<string> adj(M);
        for (int i = 0; i < M; i++) cin >> adj[i];
        vector<vector<int> > dist(M, vector<int>(M, INF));
        for (int i = 0; i < M; i++) {
            dist[i][i] = 0;
            for (int j = 0; j < M; j++) if (adj[i][j] == 'Y') dist[i][j] = 1;
        }
        for (int k = 0; k < M; k++)
            for (int i = 0; i < M; i++) if (dist[i][k] < INF)
                for (int j = 0; j < M; j++) if (dist[k][j] < INF)
                    if (dist[i][k] + dist[k][j] < dist[i][j]) dist[i][j] = dist[i][k] + dist[k][j];
        vector<int> ecc(M, 0);
        for (int i = 0; i < M; i++) {
            int e = 0;
            for (int j = 0; j < M; j++) e = max(e, dist[i][j]);
            ecc[i] = e;
        }
        // Multi-source Dijkstra: terminal vertices ecc<=K have value ecc; others get K + first finalized value in their K-ball
        vector<int> val(M, -1);
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        for (int i = 0; i < M; i++) {
            if (ecc[i] <= K) {
                val[i] = ecc[i];
                pq.push(make_pair(ecc[i], i));
            }
        }
        vector<char> done(M, 0);
        while (!pq.empty()) {
            pair<int,int> top = pq.top(); pq.pop();
            int v = top.first, x = top.second;
            if (done[x]) continue;
            if (val[x] != v) continue;
            done[x] = 1;
            for (int p = 0; p < M; p++) {
                if (done[p] || val[p] != -1) continue;
                if (dist[p][x] <= K) {
                    val[p] = K + v;
                    pq.push(make_pair(val[p], p));
                }
            }
        }
        if (val[0] == -1) cout << "INFINITE GAME\n";
        else cout << val[0] << '\n';
    }
    return 0;
}
