#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    if (!(cin >> N >> K)) {
        return 0;
    }

    vector<vector<Edge>> graph(K + 1);

    for (int i = 0; i < N; ++i) {
        int s, e, t;
        cin >> s >> e >> t;
        graph[s].push_back({e, t});
        graph[e].push_back({s, t});
    }

    vector<int> green(K + 1), red(K + 1);
    for (int i = 1; i <= K; ++i) {
        cin >> green[i] >> red[i];
    }

    const long long INF = (1LL << 62);
    vector<long long> dist(K + 1, INF);

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    // dist[v] is the earliest time Jim-Bob can leave intersection v.
    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        pair<long long, int> current = pq.top();
        pq.pop();

        long long currentTime = current.first;
        int v = current.second;

        if (currentTime != dist[v]) {
            continue;
        }

        if (v == K) {
            break;
        }

        for (const Edge &edge : graph[v]) {
            int u = edge.to;
            long long arrival = currentTime + edge.cost;

            // Intersections 1 and K have no traffic lights.
            if (u != 1 && u != K) {
                int cycle = green[u] + red[u];
                int phase = static_cast<int>(arrival % cycle);

                // At phase == green[u], the light has just turned red.
                if (phase >= green[u]) {
                    arrival += cycle - phase;
                }
            }

            if (arrival < dist[u]) {
                dist[u] = arrival;
                pq.push({arrival, u});
            }
        }
    }

    cout << dist[K] << '\n';
    return 0;
}
