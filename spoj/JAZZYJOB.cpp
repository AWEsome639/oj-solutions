#include <bits/stdc++.h>
using namespace std;
struct Edge { int to; int a; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int S, D, N;
        cin >> S >> D >> N;
        vector<int> init(S), fin(D);
        for (int i = 0; i < S; i++) cin >> init[i];
        for (int i = 0; i < D; i++) cin >> fin[i];
        int R;
        cin >> R;
        vector<vector<Edge> > adj(N);
        for (int i = 0; i < R; i++) {
            int s, c, a;
            cin >> s >> c >> a;
            adj[s].push_back(Edge{c, a});
        }
        const int INF = 0x3f3f3f3f;
        vector<int> bottle(N, INF);
        priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
        for (int i = 0; i < S; i++) {
            int x = init[i];
            if (x >= 0 && x < N && bottle[x] > 0) {
                bottle[x] = 0;
                pq.push(make_pair(0, x));
            }
        }
        while (!pq.empty()) {
            pair<int,int> cur = pq.top(); pq.pop();
            int d = cur.first, u = cur.second;
            if (d != bottle[u]) continue;
            for (size_t k = 0; k < adj[u].size(); k++) {
                const Edge &e = adj[u][k];
                int nd = max(d, e.a);
                if (nd < bottle[e.to]) {
                    bottle[e.to] = nd;
                    pq.push(make_pair(nd, e.to));
                }
            }
        }
        bool ok = true;
        int upper = 0;
        for (int i = 0; i < D; i++) {
            int f = fin[i];
            if (f < 0 || f >= N || bottle[f] == INF) { ok = false; break; }
            if (bottle[f] > upper) upper = bottle[f];
        }
        if (!ok) {
            cout << "Excessive Energy.\n";
            continue;
        }
        vector<int> dist(N, INF);
        queue<int> q;
        for (int i = 0; i < S; i++) {
            int x = init[i];
            if (x >= 0 && x < N && dist[x] > 0) {
                dist[x] = 0;
                q.push(x);
            }
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t k = 0; k < adj[u].size(); k++) {
                const Edge &e = adj[u][k];
                if (e.a <= upper && dist[e.to] == INF) {
                    dist[e.to] = dist[u] + 1;
                    q.push(e.to);
                }
            }
        }
        long long total = 0;
        for (int i = 0; i < D; i++) total += dist[fin[i]];
        cout << upper << ' ' << total << '\n';
    }
    return 0;
}
