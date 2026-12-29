#include <bits/stdc++.h>
using namespace std;
struct Edge { int to; int c; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;
    int s, t;
    cin >> s >> t;
    vector<vector<Edge> > adj(n);
    for (int i = 0; i < m; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].push_back((Edge){b, c});
        adj[b].push_back((Edge){a, c});
    }
    int layers = k + 1;
    const long long INF = (1LL << 62);
    vector<long long> dist((long long)n * layers, INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int> >, greater<pair<long long,int> > > pq;
    int startId = s * layers;
    dist[startId] = 0;
    pq.push(make_pair(0LL, startId));
    while (!pq.empty()) {
        pair<long long,int> top = pq.top(); pq.pop();
        long long d = top.first; int id = top.second;
        if (d != dist[id]) continue;
        int u = id / layers, used = id % layers;
        if (u == t) { cout << d << "\n"; return 0; }
        for (size_t e = 0; e < adj[u].size(); e++) {
            int v = adj[u][e].to, c = adj[u][e].c;
            int nid = v * layers + used;
            if (d + c < dist[nid]) {
                dist[nid] = d + c;
                pq.push(make_pair(dist[nid], nid));
            }
            if (used < k) {
                int nid2 = v * layers + used + 1;
                if (d < dist[nid2]) {
                    dist[nid2] = d;
                    pq.push(make_pair(d, nid2));
                }
            }
        }
    }
    cout << -1 << "\n";
    return 0;
}
