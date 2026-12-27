#include <bits/stdc++.h>
using namespace std;

// Edge structure: to floor, elevator index, direction (0: up, 1: down)
struct Edge {
    int to, elev, dir;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int K, N;
    cin >> K >> N;

    vector<pair<int, int>> elev(N); // (A, B)
    vector<vector<Edge>> adj(K + 1); // 1-based floor

    for (int i = 0; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        elev[i] = {a, b};
        // Up: a->b, Down: b->a
        adj[a].push_back({b, i, 0});
        adj[b].push_back({a, i, 1});
    }

    const int INF = 1e9;
    vector<int> dist(K + 1, INF);
    dist[1] = 0;

    // (time, floor)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 1});

    while (!pq.empty()) {
        int t = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (t > dist[u]) continue;

        for (const Edge& e : adj[u]) {
            int v = e.to;
            int idx = e.elev;
            int dir = e.dir;
            int a = elev[idx].first, b = elev[idx].second;
            int d = b - a;

            int next_time;
            if (dir == 0) {
                // Up: at a at t ≡ 0 mod 2d
                int cycle = 2 * d;
                int wait = (t % cycle == 0) ? 0 : (cycle - (t % cycle));
                next_time = t + wait;
                int arrive = next_time + d;
                if (arrive < dist[v]) {
                    dist[v] = arrive;
                    pq.push({arrive, v});
                }
            } else {
                // Down: at b at t ≡ d mod 2d
                int cycle = 2 * d;
                int mod = t % cycle;
                int wait;
                if (t <= d) {
                    wait = d - mod;
                } else {
                    wait = (mod <= d) ? (d - mod) : (cycle + d - mod);
                }
                if (wait < 0) wait += cycle;
                int next_time = t + wait;
                int arrive = next_time + d;
                if (arrive < dist[v]) {
                    dist[v] = arrive;
                    pq.push({arrive, v});
                }
            }
        }
    }

    cout << dist[K] * 5 << '\n';
    return 0;
}
