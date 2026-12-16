#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    int v;      /* speed limit, 0 means unknown */
    int len;    /* length */
};

int main() {
    int N, M, D;
    if (scanf("%d %d %d", &N, &M, &D) != 3) return 1;

    vector<Edge> edges;
    edges.reserve(M);
    vector<vector<int> > adj(N);
    vector<int> speedVals;
    speedVals.push_back(70); /* starting speed */

    for (int i = 0; i < M; ++i) {
        int a, b, v, l;
        if (scanf("%d %d %d %d", &a, &b, &v, &l) != 4) return 1;
        edges.push_back(Edge{b, v, l});
        adj[a].push_back((int)edges.size() - 1);
        if (v != 0) speedVals.push_back(v);
    }

    /* The arrival speed is always 70 or the limit of the last edge,
       so only those values can ever appear inside a state. */
    sort(speedVals.begin(), speedVals.end());
    speedVals.erase(unique(speedVals.begin(), speedVals.end()), speedVals.end());

    int S = (int)speedVals.size();
    vector<int> sidx(501, -1);
    for (int i = 0; i < S; ++i) sidx[speedVals[i]] = i;

    const long double INF = 1e18L;
    vector<long double> dist((size_t)N * S, INF);
    vector<int> pre((size_t)N * S, -1);

    typedef pair<long double, int> QE;
    priority_queue<QE, vector<QE>, greater<QE> > pq;

    int startState = 0 * S + sidx[70];
    dist[startState] = 0.0L;
    pq.push(QE(0.0L, startState));

    while (!pq.empty()) {
        QE cur = pq.top();
        pq.pop();
        long double d = cur.first;
        int st = cur.second;
        if (d > dist[st]) continue;

        int node = st / S;
        int s = st % S;
        int curSpeed = speedVals[s];

        for (size_t k = 0; k < adj[node].size(); ++k) {
            const Edge &e = edges[adj[node][k]];
            int ns;
            long double t;
            if (e.v != 0) {
                t = (long double)e.len / (long double)e.v;
                ns = sidx[e.v];
            } else {
                t = (long double)e.len / (long double)curSpeed;
                ns = s;
            }
            int nst = e.to * S + ns;
            long double nd = d + t;
            if (nd < dist[nst]) {
                dist[nst] = nd;
                pre[nst] = st;
                pq.push(QE(nd, nst));
            }
        }
    }

    int best = -1;
    long double bestd = INF;
    for (int s = 0; s < S; ++s) {
        int st = D * S + s;
        if (dist[st] < bestd) {
            bestd = dist[st];
            best = st;
        }
    }

    if (best < 0 || bestd >= INF) return 0; /* unreachable, not expected */

    vector<int> path;
    int st = best;
    while (st != -1) {
        path.push_back(st / S);
        st = pre[st];
    }
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); ++i) {
        if (i) printf(" ");
        printf("%d", path[i]);
    }
    printf("\n");
    return 0;
}
