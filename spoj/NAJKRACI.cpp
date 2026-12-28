#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
struct Edge { int u, v, w; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<Edge> edges(M);
    vector<vector<int>> out(N);
    for (int i = 0; i < M; i++) {
        int o, d, l; cin >> o >> d >> l; --o; --d;
        edges[i] = {o, d, l};
        out[o].push_back(i);
    }
    const long long INF = (long long)4e18;
    vector<long long> ans(M, 0), dist(N), ways(N), tot(N);
    for (int s = 0; s < N; s++) {
        fill(dist.begin(), dist.end(), INF);
        fill(ways.begin(), ways.end(), 0);
        fill(tot.begin(), tot.end(), 0);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
        dist[s] = 0;
        pq.push({0, s});
        vector<int> order;
        order.reserve(N);
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d != dist[u]) continue;
            order.push_back(u);
            for (int ei : out[u]) {
                int v = edges[ei].v;
                long long nd = d + edges[ei].w;
                if (nd < dist[v]) { dist[v] = nd; pq.push({nd, v}); }
            }
        }
        ways[s] = 1;
        for (int u : order) {
            if (ways[u] == 0) continue;
            for (int ei : out[u]) {
                int v = edges[ei].v;
                if (dist[u] + edges[ei].w == dist[v]) {
                    ways[v] += ways[u];
                    if (ways[v] >= MOD) ways[v] -= MOD;
                }
            }
        }
        for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
            int u = order[idx];
            long long val = 1;
            for (int ei : out[u]) {
                int v = edges[ei].v;
                if (dist[u] + edges[ei].w == dist[v]) {
                    val += tot[v];
                    if (val >= MOD) val -= MOD;
                }
            }
            tot[u] = val;
        }
        for (int u : order) {
            long long wu = ways[u];
            for (int ei : out[u]) {
                int v = edges[ei].v;
                if (dist[u] + edges[ei].w == dist[v]) {
                    ans[ei] = (ans[ei] + wu * tot[v]) % MOD;
                }
            }
        }
    }
    for (int i = 0; i < M; i++) cout << ans[i] % MOD << '\n';
    return 0;
}
