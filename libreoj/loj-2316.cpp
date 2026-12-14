#include <bits/stdc++.h>
using namespace std;

/* Count walks 1 -> N of length <= dist(1,N) + K.
   dp[v][e] = number of ways to reach v with length distS[v] + e.
   For an edge u->v of weight w the excess changes by d = w + distS[u] - distS[v],
   which is always >= 0, so layers are processed with e increasing.
   Inside one layer only edges with d == 0 matter; those have w == 0 and
   distS[u] == distS[v], so the layer is a DAG unless a zero cycle exists.
   A zero cycle inside the budget means infinitely many routes -> -1. */

static const long long INF = (long long)1e18;

struct Edge { int u, v, w; };

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m, K;
        long long P;
        scanf("%d %d %d %lld", &n, &m, &K, &P);
        vector<Edge> es(m);
        vector<int> headF(n + 1, -1), nxtF(m), headR(n + 1, -1), nxtR(m);
        for (int i = 0; i < m; ++i) {
            scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);
            nxtF[i] = headF[es[i].u]; headF[es[i].u] = i;
            nxtR[i] = headR[es[i].v]; headR[es[i].v] = i;
        }
        vector<long long> dS(n + 1, INF), dT(n + 1, INF);
        {
            priority_queue<pair<long long, int>, vector<pair<long long, int> >,
                           greater<pair<long long, int> > > pq;
            dS[1] = 0; pq.push(make_pair(0LL, 1));
            while (!pq.empty()) {
                pair<long long, int> tp = pq.top(); pq.pop();
                int u = tp.second;
                if (tp.first != dS[u]) continue;
                for (int e = headF[u]; e != -1; e = nxtF[e]) {
                    int v = es[e].v;
                    long long nd = tp.first + es[e].w;
                    if (nd < dS[v]) { dS[v] = nd; pq.push(make_pair(nd, v)); }
                }
            }
        }
        {
            priority_queue<pair<long long, int>, vector<pair<long long, int> >,
                           greater<pair<long long, int> > > pq;
            dT[n] = 0; pq.push(make_pair(0LL, n));
            while (!pq.empty()) {
                pair<long long, int> tp = pq.top(); pq.pop();
                int u = tp.second;
                if (tp.first != dT[u]) continue;
                for (int e = headR[u]; e != -1; e = nxtR[e]) {
                    int v = es[e].u;
                    long long nd = tp.first + es[e].w;
                    if (nd < dT[v]) { dT[v] = nd; pq.push(make_pair(nd, v)); }
                }
            }
        }
        long long d = dS[n];
        long long budget = d + K;

        /* zero-cycle detection on tight zero edges */
        vector<int> headZ(n + 1, -1), nxtZ(m), toZ(m);
        int zc = 0;
        for (int i = 0; i < m; ++i) {
            int u = es[i].u, v = es[i].v;
            if (es[i].w != 0) continue;
            if (dS[u] == INF || dT[u] == INF) continue;
            if (dS[u] != dS[v]) continue;
            if (dS[u] + dT[u] > budget) continue;
            toZ[zc] = v; nxtZ[zc] = headZ[u]; headZ[u] = zc++;
        }
        vector<char> color(n + 1, 0);   /* 0 white, 1 gray, 2 black */
        bool cyc = false;
        vector<int> stk, itStk;
        for (int s = 1; s <= n && !cyc; ++s) {
            if (color[s] || headZ[s] == -1) continue;
            stk.clear(); itStk.clear();
            stk.push_back(s); itStk.push_back(headZ[s]);
            color[s] = 1;
            while (!stk.empty() && !cyc) {
                int u = stk.back();
                int& e = itStk.back();
                if (e == -1) {
                    color[u] = 2;
                    stk.pop_back(); itStk.pop_back();
                    continue;
                }
                int v = toZ[e];
                e = nxtZ[e];
                if (color[v] == 1) { cyc = true; break; }
                if (color[v] == 0) {
                    color[v] = 1;
                    stk.push_back(v);
                    itStk.push_back(headZ[v]);
                }
            }
        }
        if (cyc) { printf("-1\n"); continue; }

        /* nodes ordered by distS, ties resolved by a topological order of the
           zero edges inside the same level */
        vector<int> nodes;
        nodes.reserve(n);
        for (int i = 1; i <= n; ++i) if (dS[i] < INF) nodes.push_back(i);
        sort(nodes.begin(), nodes.end(), [&](int a, int b) { return dS[a] < dS[b]; });
        vector<int> rankOf(n + 1, 0);
        vector<int> indeg(n + 1, 0);
        {
            size_t i = 0;
            while (i < nodes.size()) {
                size_t j = i;
                while (j < nodes.size() && dS[nodes[j]] == dS[nodes[i]]) ++j;
                /* Kahn inside the level */
                for (size_t t = i; t < j; ++t) indeg[nodes[t]] = 0;
                for (size_t t = i; t < j; ++t) {
                    int u = nodes[t];
                    for (int e = headZ[u]; e != -1; e = nxtZ[e]) ++indeg[toZ[e]];
                }
                vector<int> q;
                for (size_t t = i; t < j; ++t) if (indeg[nodes[t]] == 0) q.push_back(nodes[t]);
                int rk = 0;
                for (size_t h = 0; h < q.size(); ++h) {
                    int u = q[h];
                    rankOf[u] = rk++;
                    for (int e = headZ[u]; e != -1; e = nxtZ[e])
                        if (--indeg[toZ[e]] == 0) q.push_back(toZ[e]);
                }
                sort(nodes.begin() + i, nodes.begin() + j,
                     [&](int a, int b) { return rankOf[a] < rankOf[b]; });
                i = j;
            }
        }

        int W = K + 1;
        vector<int> dp((size_t)(n + 1) * W, 0);
        dp[(size_t)1 * W + 0] = 1 % (int)P;
        for (int e = 0; e <= K; ++e) {
            for (size_t t = 0; t < nodes.size(); ++t) {
                int v = nodes[t];
                int* dv = &dp[(size_t)v * W];
                for (int ei = headR[v]; ei != -1; ei = nxtR[ei]) {
                    int u = es[ei].u;
                    if (dS[u] == INF) continue;
                    long long delta = (long long)es[ei].w + dS[u] - dS[v];
                    if (delta < 0 || delta > e) continue;
                    int val = dp[(size_t)u * W + (e - (int)delta)];
                    if (!val) continue;
                    int nv = dv[e] + val;
                    if (nv >= (int)P) nv -= (int)P;
                    dv[e] = nv;
                }
            }
        }
        long long ans = 0;
        for (int e = 0; e <= K; ++e) {
            ans += dp[(size_t)n * W + e];
            if (ans >= P) ans -= P;
        }
        ans %= P;
        printf("%lld\n", ans);
    }
    return 0;
}
