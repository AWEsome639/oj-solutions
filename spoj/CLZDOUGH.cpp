#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, C, M;
        scanf("%d %d %d", &N, &C, &M);
        const ll INF = (ll)4e18;
        vector<vector<ll>> d(N, vector<ll>(N, INF));
        for (int i = 0; i < N; ++i) d[i][i] = 0;
        for (int i = 0; i < M; ++i) {
            int u, v; ll w;
            scanf("%d %d %lld", &u, &v, &w);
            if (u >= 0 && u < N && v >= 0 && v < N && w < d[u][v]) {
                d[u][v] = d[v][u] = w;
            }
        }
        for (int k = 0; k < N; ++k)
            for (int i = 0; i < N; ++i) {
                if (d[i][k] >= INF) continue;
                for (int j = 0; j < N; ++j) {
                    if (d[k][j] >= INF) continue;
                    ll nd = d[i][k] + d[k][j];
                    if (nd < d[i][j]) d[i][j] = nd;
                }
            }
        vector<ll> vals;
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j)
                if (d[i][j] < INF) vals.push_back(d[i][j]);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        auto feasible = [&](ll R) -> bool {
            vector<vector<int>> adj(N);
            for (int i = 0; i < N; ++i)
                for (int j = 0; j < N; ++j)
                    if (i != j && d[i][j] <= R) adj[i].push_back(j);
            vector<int> hop(N);
            vector<int> q(N);
            for (int s = 0; s < N; ++s) {
                fill(hop.begin(), hop.end(), -1);
                int head = 0, tail = 0;
                q[tail++] = s; hop[s] = 0;
                while (head < tail) {
                    int u = q[head++];
                    if (hop[u] >= C) continue;
                    for (int v : adj[u]) if (hop[v] == -1) {
                        hop[v] = hop[u] + 1;
                        q[tail++] = v;
                    }
                }
                for (int i = 0; i < N; ++i) if (hop[i] == -1 || hop[i] > C) return false;
            }
            return true;
        };
        int lo = 0, hi = (int)vals.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (feasible(vals[mid])) hi = mid;
            else lo = mid + 1;
        }
        out += to_string(vals.empty() ? 0 : vals[lo]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
