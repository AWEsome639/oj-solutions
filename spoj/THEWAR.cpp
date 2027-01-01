#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int N;
        scanf("%d", &N);
        vector<vector<int>> w(N, vector<int>(N));
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                scanf("%d", &w[i][j]);
        int K;
        scanf("%d", &K);

        const double INF = 1e18;
        vector<vector<double>> dist(N, vector<double>(K + 1, INF));
        priority_queue<tuple<double,int,int>,
                       vector<tuple<double,int,int>>,
                       greater<tuple<double,int,int>>> pq;

        dist[0][K] = 0.0;
        pq.push(make_tuple(0.0, 0, K));

        while (!pq.empty()) {
            tuple<double,int,int> top = pq.top();
            pq.pop();
            double d = get<0>(top);
            int u = get<1>(top);
            int k = get<2>(top);
            if (d > dist[u][k]) continue;

            for (int v = 0; v < N; v++) {
                if (v == u) continue;
                // travel without halving this edge
                if (dist[v][k] > d + w[u][v]) {
                    dist[v][k] = d + w[u][v];
                    pq.push(make_tuple(dist[v][k], v, k));
                }
                // spend one Divyastra to halve this edge
                if (k > 0 && dist[v][k - 1] > d + w[u][v] / 2.0) {
                    dist[v][k - 1] = d + w[u][v] / 2.0;
                    pq.push(make_tuple(dist[v][k - 1], v, k - 1));
                }
            }
        }

        double ans = INF;
        for (int k = 0; k <= K; k++) ans = min(ans, dist[1][k]);
        printf("%.1f\n", ans);
    }
    return 0;
}
