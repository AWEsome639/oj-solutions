#include <bits/stdc++.h>
using namespace std;
static int gcdInt(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
struct Edge { int to; int w; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    for (int tc = 0; tc < 10; tc++) {
        int N, E;
        if (!(cin >> N >> E)) break;
        vector<vector<Edge> > adj(N + 1);
        for (int i = 0; i < E; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(Edge{b, 1});
            adj[b].push_back(Edge{a, -1});
        }
        vector<long long> d(N + 1, 0);
        vector<char> vis(N + 1, 0);
        long long g = 0;
        long long sumRange = 0;
        vector<int> q;
        q.reserve(N);
        for (int s = 1; s <= N; s++) {
            if (vis[s]) continue;
            long long mind = 0, maxd = 0;
            q.clear();
            vis[s] = 1; d[s] = 0; q.push_back(s);
            for (size_t qi = 0; qi < q.size(); qi++) {
                int u = q[qi];
                for (const Edge& e : adj[u]) {
                    int v = e.to;
                    if (!vis[v]) {
                        vis[v] = 1;
                        d[v] = d[u] + e.w;
                        if (d[v] < mind) mind = d[v];
                        if (d[v] > maxd) maxd = d[v];
                        q.push_back(v);
                    } else {
                        long long diff = d[u] + e.w - d[v];
                        if (diff < 0) diff = -diff;
                        if (diff > 0) g = gcdInt((int)g, (int)min(diff, (long long)2000000000));
                    }
                }
            }
            sumRange += (maxd - mind + 1);
        }
        // Actually gcd may exceed int? diff can be up to N; use long long gcd safer:
        // recompute using ll gcd? We'll keep int cast safe since diff<=N<=1e5; g<=1e5.
        if (g == 0) {
            if (sumRange < 3) cout << "-1 -1\n";
            else cout << sumRange << " 3\n";
        } else {
            if (g < 3) { cout << "-1 -1\n"; continue; }
            long long minM = -1;
            for (long long dd = 3; dd * dd <= g; dd++) {
                if (g % dd == 0) { minM = dd; break; }
            }
            if (minM == -1) {
                if (g % 2 == 0 && g / 2 >= 3) minM = g / 2;
                else minM = g;
            }
            cout << g << " " << minM << "\n";
        }
    }
    return 0;
}
