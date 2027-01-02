#include <bits/stdc++.h>
using namespace std;

// DRAWIT - Can you draw it or not?
// Undirected multigraph, single-stroke (Euler trail) test.
// Conditions (matching accepted reference solutions):
//   1) every vertex 1..N is reachable from vertex 1 (connected);
//   2) number of odd-degree vertices is 0 (circuit) or 2 (trail).
// Start vertex:
//   - circuit (0 odd): start at 1;
//   - trail (2 odd): the smallest-numbered odd vertex.

const int MAXN = 105;

vector<int> adj[MAXN];
int deg[MAXN], used[MAXN];

void dfs(int v) {
    used[v] = 1;
    for (int u : adj[v]) {
        if (!used[u]) dfs(u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;

        for (int i = 1; i <= N; ++i) {
            adj[i].clear();
            deg[i] = 0;
            used[i] = 0;
        }

        for (int i = 0; i < K; ++i) {
            int S, D, M;
            cin >> S >> D >> M;
            adj[S].push_back(D);
            adj[D].push_back(S);
            deg[S] += M;
            deg[D] += M;
        }

        dfs(1);

        bool connected = true;
        for (int i = 1; i <= N; ++i) {
            if (!used[i]) { connected = false; break; }
        }

        vector<int> odd;
        for (int i = 1; i <= N; ++i) {
            if (deg[i] & 1) odd.push_back(i);
        }

        if (!connected || odd.size() > 2) {
            cout << "NO\n";
        } else if (odd.size() == 0) {
            cout << "YES 1\n";
        } else {
            cout << "YES " << odd[0] << "\n";
        }
    }
    return 0;
}
