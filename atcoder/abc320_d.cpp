#include <bits/stdc++.h>
using namespace std;

// BFS queue element: (person, x, y)
typedef long long ll;
typedef pair<ll, ll> pll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    // Adjacency list: for each person, store (neighbor, dx, dy)
    vector<vector<tuple<int, ll, ll>>> adj(N + 1);

    for (int i = 0; i < M; ++i) {
        int A, B;
        ll X, Y;
        cin >> A >> B >> X >> Y;
        adj[A].emplace_back(B, X, Y);
        adj[B].emplace_back(A, -X, -Y); // reverse direction
    }

    // -1: not visited, 0: visited
    vector<int> vis(N + 1, -1);
    vector<pll> coord(N + 1, {0, 0});

    queue<int> q;
    vis[1] = 0;
    coord[1] = {0, 0};
    q.push(1);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        ll ux = coord[u].first, uy = coord[u].second;
        for (auto &e : adj[u]) {
            int v;
            ll dx, dy;
            tie(v, dx, dy) = e;
            if (vis[v] == -1) {
                vis[v] = 0;
                coord[v] = {ux + dx, uy + dy};
                q.push(v);
            }
        }
    }

    // Output
    for (int i = 1; i <= N; ++i) {
        if (vis[i] == -1) {
            cout << "undecidable\n";
        } else {
            cout << coord[i].first << " " << coord[i].second << "\n";
        }
    }
    return 0;
}
