#include <bits/stdc++.h>
// ASCII-only comments

using namespace std;

int main() {
    int N, D;
    cin >> N >> D;
    vector<pair<int, int>> pos(N);
    for (int i = 0; i < N; ++i) {
        cin >> pos[i].first >> pos[i].second;
    }

    // Build adjacency list: connect i and j if distance <= D
    vector<vector<int>> adj(N);
    int D2 = D * D;
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int dx = pos[i].first - pos[j].first;
            int dy = pos[i].second - pos[j].second;
            int dist2 = dx * dx + dy * dy;
            if (dist2 <= D2) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }

    // BFS from person 1 (index 0)
    vector<bool> infected(N, false);
    queue<int> q;
    infected[0] = true;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!infected[v]) {
                infected[v] = true;
                q.push(v);
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        cout << (infected[i] ? "Yes" : "No") << endl;
    }
    return 0;
}
