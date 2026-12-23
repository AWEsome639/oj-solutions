#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, tc = 0;
    const long long INF = 4000000000000000000LL;
    while (cin >> N) {
        if (N == 0) break;
        ++tc;
        vector<string> names(N);
        vector<vector<long long>> dist(N, vector<long long>(N, INF));
        for (int i = 0; i < N; ++i) {
            cin >> names[i];
            dist[i][i] = 0;
            for (int j = 0; j < N; ++j) {
                long long w;
                cin >> w;
                if (i == j) {
                    if (w < 0) dist[i][i] = w;
                } else if (w != 0) {
                    dist[i][j] = w;
                }
            }
        }
        for (int k = 0; k < N; ++k) {
            for (int i = 0; i < N; ++i) {
                if (dist[i][k] >= INF) continue;
                for (int j = 0; j < N; ++j) {
                    if (dist[k][j] >= INF) continue;
                    long long nd = dist[i][k] + dist[k][j];
                    if (nd < -INF) nd = -INF;
                    if (nd < dist[i][j]) dist[i][j] = nd;
                }
            }
        }
        vector<int> negNodes;
        for (int k = 0; k < N; ++k) if (dist[k][k] < 0) negNodes.push_back(k);
        int Q;
        cin >> Q;
        cout << "Case #" << tc << ":\n";
        while (Q--) {
            int u, v;
            cin >> u >> v;
            bool neg = false;
            for (int k : negNodes) {
                if (dist[u][k] < INF && dist[k][v] < INF) { neg = true; break; }
            }
            if (neg) {
                cout << "NEGATIVE CYCLE\n";
            } else if (dist[u][v] >= INF) {
                cout << names[u] << '-' << names[v] << " NOT REACHABLE\n";
            } else {
                cout << names[u] << '-' << names[v] << ' ' << dist[u][v] << '\n';
            }
        }
    }
    return 0;
}
