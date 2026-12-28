#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<bool> forced(N - 1, false);
    vector<vector<int>> adj(N - 1);

    for (int i = 0; i < M; ++i) {
        int s, t;
        cin >> s >> t;
        if (s == N - 1) {
            forced[t] = true;
        } else if (t == N - 1) {
            forced[s] = true;
        } else {
            adj[s].push_back(t);
            adj[t].push_back(s);
        }
    }

    if (M == 0) {
        cout << 0 << "\n";
        return 0;
    }

    vector<int> color(N - 1, -1);
    bool possible = true;

    for (int v = 0; v < N - 1; ++v) {
        if (color[v] != -1) continue;
        if (adj[v].empty()) {
            color[v] = 0;
            continue;
        }

        queue<int> q;
        color[v] = 0;
        q.push(v);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int w : adj[u]) {
                if (color[w] == -1) {
                    color[w] = color[u] ^ 1;
                    q.push(w);
                } else if (color[w] == color[u]) {
                    possible = false;
                }
            }
        }
    }

    if (!possible) {
        cout << 2 << "\n";
        return 0;
    }

    vector<bool> visited(N - 1, false);
    for (int v = 0; v < N - 1; ++v) {
        if (visited[v]) continue;
        if (adj[v].empty()) {
            visited[v] = true;
            continue;
        }

        queue<int> q;
        q.push(v);
        visited[v] = true;

        bool hasForced0 = false, hasForced1 = false;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (forced[u]) {
                if (color[u] == 0) hasForced0 = true;
                else hasForced1 = true;
            }

            for (int w : adj[u]) {
                if (!visited[w]) {
                    visited[w] = true;
                    q.push(w);
                }
            }
        }

        if (hasForced0 && hasForced1) {
            possible = false;
            break;
        }
    }

    cout << (possible ? 1 : 2) << "\n";
    return 0;
}
