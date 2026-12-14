#include <bits/stdc++.h>
using namespace std;

int main() {
    int M, N, K;
    scanf("%d %d %d", &M, &N, &K);

    vector<int> px, py;
    vector<char> sw;
    map<pair<int,int>, int> id;

    auto addNode = [&](int x, int y, int isSw) {
        pair<int,int> key = make_pair(x, y);
        if (id.count(key)) {
            if (isSw) sw[id[key]] = 1;
            return id[key];
        }
        int i = (int)px.size();
        id[key] = i;
        px.push_back(x); py.push_back(y); sw.push_back((char)isSw);
        return i;
    };

    int A = addNode(1, 1, 0);
    int B = addNode(M, N, 0);
    for (int i = 0; i < K; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        addNode(x, y, 1);
    }

    int nodes = (int)px.size();
    vector<vector<pair<int,long long>>> adj(2 * nodes);

    map<int, vector<pair<int,int>>> col, row;
    for (int i = 0; i < nodes; i++) {
        col[px[i]].push_back(make_pair(py[i], i));
        row[py[i]].push_back(make_pair(px[i], i));
    }

    for (auto &kv : col) {
        auto &v = kv.second;
        sort(v.begin(), v.end());
        for (int i = 1; i < (int)v.size(); i++) {
            long long w = v[i].first - v[i-1].first;
            int a = v[i-1].second, b = v[i].second;
            adj[2*a].push_back(make_pair(2*b, w));
            adj[2*b].push_back(make_pair(2*a, w));
        }
    }
    for (auto &kv : row) {
        auto &v = kv.second;
        sort(v.begin(), v.end());
        for (int i = 1; i < (int)v.size(); i++) {
            long long w = v[i].first - v[i-1].first;
            int a = v[i-1].second, b = v[i].second;
            adj[2*a+1].push_back(make_pair(2*b+1, w));
            adj[2*b+1].push_back(make_pair(2*a+1, w));
        }
    }
    for (int i = 0; i < nodes; i++) {
        if (sw[i]) {
            adj[2*i].push_back(make_pair(2*i+1, 1LL));
            adj[2*i+1].push_back(make_pair(2*i, 1LL));
        }
    }

    const long long INF = (long long)4e18;
    vector<long long> dist(2*nodes, INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[2*A] = 0;
    pq.push(make_pair(0, 2*A));
    while (!pq.empty()) {
        pair<long long,int> t = pq.top(); pq.pop();
        long long d = t.first; int u = t.second;
        if (d != dist[u]) continue;
        for (auto &e : adj[u]) {
            if (dist[e.first] > d + e.second) {
                dist[e.first] = d + e.second;
                pq.push(make_pair(dist[e.first], e.first));
            }
        }
    }

    long long ans = min(dist[2*B], dist[2*B+1]);
    if (ans >= INF) printf("-1\n");
    else printf("%lld\n", ans);
    return 0;
}
// Time: O((N+K) log (N+K)), Memory: O(N+K)
