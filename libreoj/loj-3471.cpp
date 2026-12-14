#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

struct Edge {
    int to;
    ll w;
};

int main() {
    int N, M;
    scanf("%d%d", &N, &M);
    vector<int> A(M), B(M), C(M);
    vector<ll> P(M);
    map<pair<int,int>, ll> sumMap;
    for (int i = 0; i < M; i++) {
        scanf("%d%d%d%lld", &A[i], &B[i], &C[i], &P[i]);
        sumMap[{A[i], C[i]}] += P[i];
        sumMap[{B[i], C[i]}] += P[i];
    }
    vector<vector<Edge>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        ll su = sumMap[{A[i], C[i]}];
        ll sv = sumMap[{B[i], C[i]}];
        ll wu = min(P[i], su - P[i]);
        ll wv = min(P[i], sv - P[i]);
        adj[A[i]].push_back({B[i], wu});
        adj[B[i]].push_back({A[i], wv});
    }
    vector<ll> dist(N + 1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dist[1] = 0;
    pq.push(make_pair(0LL, 1));
    while (!pq.empty()) {
        pair<ll,int> top = pq.top(); pq.pop();
        ll d = top.first; int u = top.second;
        if (d != dist[u]) continue;
        for (int e = 0; e < (int)adj[u].size(); e++) {
            int v = adj[u][e].to;
            ll w = adj[u][e].w;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    if (dist[N] >= INF) printf("-1\n");
    else printf("%lld\n", dist[N]);
    return 0;
}
// Time: O((N+M) log N), Memory: O(N+M)
