#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, P, K;
    cin >> N >> P >> K;

    vector<vector<Edge>> g(N + 1);
    int maxL = 0;
    for (int i = 0; i < P; ++i) {
        int a, b, l;
        cin >> a >> b >> l;
        g[a].push_back({b, l});
        g[b].push_back({a, l});
        maxL = max(maxL, l);
    }

    // Check connectivity from 1 to N using simple BFS
    {
        vector<bool> vis(N + 1, false);
        queue<int> q;
        q.push(1);
        vis[1] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) {
                if (!vis[e.to]) {
                    vis[e.to] = true;
                    q.push(e.to);
                }
            }
        }
        if (!vis[N]) {
            cout << -1 << "\n";
            return 0;
        }
    }

    // Binary search on answer X
    int lo = 0, hi = maxL;
    int ans = -1;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;

        // 0-1 BFS: edge cost 0 if w <= mid, else 1
        vector<int> dist(N + 1, INT_MAX);
        deque<int> dq;
        dist[1] = 0;
        dq.push_front(1);

        while (!dq.empty()) {
            int u = dq.front(); dq.pop_front();
            for (auto &e : g[u]) {
                int cost = (e.w > mid) ? 1 : 0;
                if (dist[u] + cost < dist[e.to]) {
                    dist[e.to] = dist[u] + cost;
                    if (cost == 0) dq.push_front(e.to);
                    else dq.push_back(e.to);
                }
            }
        }

        if (dist[N] <= K) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    cout << ans << "\n";
    return 0;
}
