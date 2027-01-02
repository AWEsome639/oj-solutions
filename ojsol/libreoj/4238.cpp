#include <bits/stdc++.h>
using namespace std;

// LOJ #4238 Hipster Jazz
// Greedy local improvement: maintain color per vertex. Whenever a vertex has
// more same-color than opposite-color friends, flip it. Each flip strictly
// increases the number of cut edges, so the process terminates. At termination
// every vertex has at least as many opposite-color as same-color friends.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> color(N, 0);  // 0 = P, 1 = S

    bool changed = true;
    while (changed) {
        changed = false;
        for (int v = 0; v < N; ++v) {
            int same = 0, opp = 0;
            for (int u : adj[v]) {
                if (color[u] == color[v]) ++same;
                else ++opp;
            }
            if (opp < same) {
                color[v] ^= 1;
                changed = true;
            }
        }
    }

    string out;
    for (int v = 0; v < N; ++v) out += (color[v] == 0 ? 'P' : 'S');
    cout << out << '\n';
    return 0;
}
