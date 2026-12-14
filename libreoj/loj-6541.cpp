#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, K, Q;
    scanf("%d%d%d%d", &n, &m, &K, &Q);
    vector<vector<tuple<int, long long, int>>> adj(n + 1);
    vector<int> eu(m), ev(m);
    vector<long long> ew(m);
    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        scanf("%d%d%lld", &u, &v, &w);
        eu[i] = u; ev[i] = v; ew[i] = w;
        adj[u].push_back(make_tuple(v, w, i));
        adj[v].push_back(make_tuple(u, w, i));
    }
    vector<int> col(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &col[i]);
    multiset<long long> ms;
    vector<char> diff(m);
    for (int i = 0; i < m; i++) {
        diff[i] = (col[eu[i]] != col[ev[i]]);
        if (diff[i]) ms.insert(ew[i]);
    }
    while (Q--) {
        int x, k;
        scanf("%d%d", &x, &k);
        if (col[x] != k) {
            for (auto &e : adj[x]) {
                int id = get<2>(e); long long w = get<1>(e);
                if (diff[id]) ms.erase(ms.find(w));
            }
            col[x] = k;
            for (auto &e : adj[x]) {
                int y = get<0>(e), id = get<2>(e); long long w = get<1>(e);
                diff[id] = (col[x] != col[y]);
                if (diff[id]) ms.insert(w);
            }
        }
        printf("%lld\n", *ms.begin());
    }
    return 0;
}
// Time: O((m+Q) log m), Memory: O(n+m)
