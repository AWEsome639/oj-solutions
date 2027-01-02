#include <bits/stdc++.h>
using namespace std;
static const long long INF = (long long)4e18;
int main() {
    int R, C;
    if (scanf("%d %d", &R, &C) != 2) return 1;
    vector<vector<long long> > A(R, vector<long long>(C, 0)), B(R, vector<long long>(C, 0));
    for (int i = 0; i < R; i++)
        for (int j = 0; j + 1 < C; j++) scanf("%lld", &A[i][j]);
    for (int i = 0; i + 1 < R; i++)
        for (int j = 0; j < C; j++) scanf("%lld", &B[i][j]);
    int nstate = R * C * 2;
    vector<long long> dist(nstate, INF);
    auto id = [&](int r, int c, int mode) { return ((r * C) + c) * 2 + mode; };
    typedef pair<long long, int> P;
    priority_queue<P, vector<P>, greater<P> > pq;
    dist[id(0, 0, 0)] = 0;
    pq.push(P(0, id(0, 0, 0)));
    while (!pq.empty()) {
        P top = pq.top(); pq.pop();
        long long d = top.first;
        int s = top.second;
        if (d != dist[s]) continue;
        int mode = s % 2;
        int cell = s / 2;
        int r = cell / C, c = cell % C;
        vector<pair<int, long long> > nx;
        if (mode == 0) {
            if (c + 1 < C) nx.push_back(make_pair(id(r, c + 1, 0), A[r][c]));
            if (c - 1 >= 0) nx.push_back(make_pair(id(r, c - 1, 0), A[r][c - 1]));
            if (r + 1 < R) nx.push_back(make_pair(id(r + 1, c, 0), B[r][c]));
            nx.push_back(make_pair(id(r, c, 1), 1LL));
        } else {
            if (r - 1 >= 0) nx.push_back(make_pair(id(r - 1, c, 1), 1LL));
            nx.push_back(make_pair(id(r, c, 0), 0LL));
        }
        for (size_t k = 0; k < nx.size(); k++) {
            long long nd = d + nx[k].second;
            if (nd < dist[nx[k].first]) { dist[nx[k].first] = nd; pq.push(P(nd, nx[k].first)); }
        }
    }
    long long ans = min(dist[id(R - 1, C - 1, 0)], dist[id(R - 1, C - 1, 1)]);
    printf("%lld\n", ans);
    return 0;
}
