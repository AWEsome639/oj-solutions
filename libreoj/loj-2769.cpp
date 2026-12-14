#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> eu, ev, ew;
    eu.reserve(1000000); ev.reserve(1000000); ew.reserve(1000000);
    for (int k = 0; k < m; ++k) {
        int s;
        scanf("%d", &s);
        int vprev;
        scanf("%d", &vprev);
        for (int j = 1; j <= s; ++j) {
            int t, vnext;
            scanf("%d %d", &t, &vnext);
            eu.push_back(vprev);
            ev.push_back(vnext);
            ew.push_back(t);
            vprev = vnext;
        }
    }
    int E = eu.size();
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < E; ++i) deg[eu[i]]++;
    vector<int> off(n + 2, 0);
    for (int i = 1; i <= n; ++i) off[i + 1] = off[i] + deg[i];
    vector<int> to(E), wt(E), cur(n + 1);
    for (int i = 1; i <= n; ++i) cur[i] = off[i];
    for (int i = 0; i < E; ++i) {
        int p = cur[eu[i]]++;
        to[p] = ev[i];
        wt[p] = ew[i];
    }

    const long long INF = (1LL << 62);
    vector<long long> distT(n + 1, INF), distS(n + 1, -1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    distT[1] = 0; distS[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        long long d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != distT[u]) continue;
        for (int i = off[u]; i < off[u + 1]; ++i) {
            int v = to[i];
            long long nt = distT[u] + wt[i];
            long long ns = distS[u] + 1LL * wt[i] * wt[i];
            if (nt < distT[v]) {
                distT[v] = nt; distS[v] = ns;
                pq.push({nt, v});
            } else if (nt == distT[v] && ns > distS[v]) {
                distS[v] = ns;
                pq.push({nt, v});
            }
        }
    }
    if (distT[n] == INF) {
        printf("-1\n");
    } else {
        printf("%lld %lld\n", distT[n], distS[n]);
    }
    return 0;
}
// Time: O((n+E) log n), Memory: O(n+E)
