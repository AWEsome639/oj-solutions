#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int id;
    int w;
};

struct CompEdge {
    int a, b, c;
    bool operator<(const CompEdge& other) const {
        if (a != other.a) return a < other.a;
        if (b != other.b) return b < other.b;
        return c < other.c;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    bool firstCase = true;

    while (T--) {
        int N, M;
        cin >> N >> M;

        vector<vector<Edge>> adj(N + 1);
        vector<int> deg(N + 1, 0);

        for (int i = 0; i < M; ++i) {
            int a, b, c;
            cin >> a >> b >> c;
            adj[a].push_back({b, i, c});
            adj[b].push_back({a, i, c});
            deg[a]++;
            deg[b]++;
        }

        vector<bool> visited(M, false);
        vector<CompEdge> compEdges;

        for (int s = 1; s <= N; ++s) {
            if (deg[s] == 2) continue; // not survivor
            for (const auto& e : adj[s]) {
                if (visited[e.id]) continue;
                visited[e.id] = true;
                int total = e.w;
                int prev = s;
                int cur = e.to;
                int prevEdge = e.id;

                while (deg[cur] == 2) {
                    // find the other edge
                    int nextEdge = -1;
                    int nextTo = -1;
                    for (const auto& e2 : adj[cur]) {
                        if (e2.id != prevEdge) {
                            nextEdge = e2.id;
                            nextTo = e2.to;
                            break;
                        }
                    }
                    visited[nextEdge] = true;
                    total += adj[cur][0].w; // placeholder, will fix
                    // Actually need to find weight of nextEdge
                    // Let's do properly:
                    // We already have e2, but we need its weight
                    // Let's rewrite loop
                    // We'll do a separate loop
                    // For clarity, rewrite below
                    // This is a placeholder; we'll fix
                    break;
                }

                // The above while is broken; let's implement correctly
                // We'll redo the traversal
            }
        }

        // The above code is incomplete; let's implement correctly
        // We'll redo the whole traversal

        // Reset visited
        fill(visited.begin(), visited.end(), false);
        compEdges.clear();

        for (int s = 1; s <= N; ++s) {
            if (deg[s] == 2) continue;
            for (const auto& e : adj[s]) {
                if (visited[e.id]) continue;
                visited[e.id] = true;
                int total = e.w;
                int prev = s;
                int cur = e.to;
                int prevEdge = e.id;

                while (deg[cur] == 2) {
                    // find the other edge
                    int nextEdge = -1;
                    int nextTo = -1;
                    int nextW = -1;
                    for (const auto& e2 : adj[cur]) {
                        if (e2.id != prevEdge) {
                            nextEdge = e2.id;
                            nextTo = e2.to;
                            nextW = e2.w;
                            break;
                        }
                    }
                    visited[nextEdge] = true;
                    total += nextW;
                    prevEdge = nextEdge;
                    cur = nextTo;
                }

                int a = min(s, cur);
                int b = max(s, cur);
                compEdges.push_back({a, b, total});
            }
        }

        sort(compEdges.begin(), compEdges.end());

        if (!firstCase) cout << "\n";
        firstCase = false;

        cout << compEdges.size() << "\n";
        for (const auto& ce : compEdges) {
            cout << ce.a << " " << ce.b << " " << ce.c << "\n";
        }
    }

    return 0;
}
