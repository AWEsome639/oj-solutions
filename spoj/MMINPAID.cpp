#include <bits/stdc++.h>
using namespace std;
struct Road { int a, b, c; long long P, R; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, m;
    if (!(cin >> N >> m)) return 0;
    vector<Road> roads(m);
    for (int i = 0; i < m; i++) {
        cin >> roads[i].a >> roads[i].b >> roads[i].c >> roads[i].P >> roads[i].R;
        roads[i].a--; roads[i].b--; roads[i].c--;
    }
    int masks = 1 << N;
    const long long INF = (long long)4e18;
    vector<long long> dist((size_t)masks * N, INF);
    auto id = [&](int city, int mask) { return (size_t)mask * N + city; };
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[id(0, 1)] = 0;
    pq.push({0, id(0, 1)});
    while (!pq.empty()) {
        auto [d, state] = pq.top(); pq.pop();
        if (d != dist[state]) continue;
        int mask = state / N, city = state % N;
        for (int i = 0; i < m; i++) {
            if (roads[i].a != city) continue;
            long long cost = (mask & (1 << roads[i].c)) ? roads[i].P : roads[i].R;
            int nmask = mask | (1 << roads[i].b);
            int nid = (int)id(roads[i].b, nmask);
            long long nd = d + cost;
            if (nd < dist[nid]) { dist[nid] = nd; pq.push({nd, nid}); }
        }
    }
    long long ans = INF;
    for (int mask = 0; mask < masks; mask++) ans = min(ans, dist[id(N - 1, mask)]);
    if (ans >= INF / 2) cout << "impossible\n";
    else cout << ans << '\n';
    return 0;
}
