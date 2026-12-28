#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int tc = 0; tc < 5; ++tc) {
        int N, A0, B0, L0, A1, B1, L1;
        cin >> N >> A0 >> B0 >> L0 >> A1 >> B1 >> L1;

        vector<Edge> edges;

        // P[i] - P[i-1] <= 1  -> edge (i-1 -> i, 1)
        // P[i-1] - P[i] <= 0  -> edge (i -> i-1, 0)
        for (int i = 1; i <= N; ++i) {
            edges.push_back({i-1, i, 1});
            edges.push_back({i, i-1, 0});
        }

        // L0 windows: zeros in [A0,B0] => ones in [L0-B0, L0-A0]
        // P[i+L0] - P[i] <= L0-A0 -> edge (i -> i+L0, L0-A0)
        // P[i] - P[i+L0] <= B0-L0 -> edge (i+L0 -> i, B0-L0)
        for (int i = 0; i + L0 <= N; ++i) {
            edges.push_back({i, i+L0, L0 - A0});
            edges.push_back({i+L0, i, B0 - L0});
        }

        // L1 windows: ones in [A1,B1]
        // P[i+L1] - P[i] <= B1 -> edge (i -> i+L1, B1)
        // P[i] - P[i+L1] <= -A1 -> edge (i+L1 -> i, -A1)
        for (int i = 0; i + L1 <= N; ++i) {
            edges.push_back({i, i+L1, B1});
            edges.push_back({i+L1, i, -A1});
        }

        // Bellman-Ford with all dist = 0 (super source)
        vector<int> dist(N+1, 0);
        bool negCycle = false;

        for (int iter = 0; iter <= N; ++iter) {
            bool updated = false;
            for (const auto& e : edges) {
                if (dist[e.u] + e.w < dist[e.v]) {
                    dist[e.v] = dist[e.u] + e.w;
                    updated = true;
                    if (iter == N) {
                        negCycle = true;
                        break;
                    }
                }
            }
            if (negCycle) break;
            if (!updated) break;
        }

        if (negCycle) {
            cout << -1 << "\n";
            continue;
        }

        // P[i] = dist[i] - dist[0]
        vector<int> P(N+1);
        for (int i = 0; i <= N; ++i) P[i] = dist[i] - dist[0];

        string ans;
        for (int i = 1; i <= N; ++i) {
            if (P[i] > P[i-1]) ans.push_back('1');
            else ans.push_back('0');
        }
        cout << ans << "\n";
    }

    return 0;
}
