// bzoj P2400 - Spoj 839 Optimal Marks
// Minimise sum over edges of (val[u] xor val[v]); among minimisers, minimise
// the sum of all vertex values. Negative input value = free vertex.
//
// Key fact: every bit of every value can be decided independently. For a bit b
// the edge contribution is "number of edges whose endpoints differ at bit b",
// so the objective splits into 31 independent 0/1 labelings. Each of them is a
// min s-t cut: source side = bit 1, sink side = bit 0, one unit-capacity arc in
// each direction per graph edge, and an infinite arc pinning every fixed value
// to its side. The cut value is the number of disagreeing edges for that bit.
//
// Tie-break: after the max flow the residual-reachable set from the source is
// the inclusion-minimal source side, hence it is contained in the source side
// of every min cut and therefore has the fewest vertices. That is exactly the
// "fewest vertices carrying bit b" we need, so the vertex sum comes for free.
#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;

struct Dinic {
    int n;
    vector<int> head, nxt, to, cap, level, iter;

    explicit Dinic(int n_) : n(n_), head(n_, -1) {}

    void add(int u, int v, int c) {
        to.push_back(v);
        cap.push_back(c);
        nxt.push_back(head[u]);
        head[u] = (int)to.size() - 1;
        to.push_back(u);
        cap.push_back(0);
        nxt.push_back(head[v]);
        head[v] = (int)to.size() - 1;
    }

    bool bfs(int s, int t) {
        level.assign(n, -1);
        deque<int> q;
        level[s] = 0;
        q.push_back(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (cap[e] > 0 && level[to[e]] < 0) {
                    level[to[e]] = level[u] + 1;
                    q.push_back(to[e]);
                }
            }
        }
        return level[t] >= 0;
    }

    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &e = iter[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] > 0 && level[v] == level[u] + 1) {
                int d = dfs(v, t, f < cap[e] ? f : cap[e]);
                if (d > 0) {
                    cap[e] -= d;
                    cap[e ^ 1] += d;
                    return d;
                }
            }
        }
        level[u] = -1;
        return 0;
    }

    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            iter = head;
            for (;;) {
                int f = dfs(s, t, INF);
                if (f == 0) break;
                flow += f;
            }
        }
        return flow;
    }

    void markSourceSide(int s, vector<char> &vis) const {
        vis.assign(n, 0);
        deque<int> q;
        vis[s] = 1;
        q.push_back(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (cap[e] > 0 && !vis[to[e]]) {
                    vis[to[e]] = 1;
                    q.push_back(to[e]);
                }
            }
        }
    }
};

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    vector<long long> val(n);
    for (int i = 0; i < n; i++) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        val[i] = x;
    }

    vector<int> eu(m), ev(m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
        --eu[i];
        --ev[i];
    }

    long long graphValue = 0;  // sum over edges of val[u] xor val[v]
    long long vertexSum = 0;   // sum of all vertex values

    for (int b = 0; b <= 30; b++) {
        Dinic din(n + 2);
        int S = n, T = n + 1;
        for (int i = 0; i < n; i++) {
            if (val[i] >= 0) {
                if ((val[i] >> b) & 1) {
                    din.add(S, i, INF);  // fixed to 1: keep it on the source side
                } else {
                    din.add(i, T, INF);  // fixed to 0: keep it on the sink side
                }
            }
        }
        for (int i = 0; i < m; i++) {
            din.add(eu[i], ev[i], 1);
            din.add(ev[i], eu[i], 1);
        }

        int cut = din.maxflow(S, T);
        graphValue += ((long long)cut) << b;

        vector<char> inSource;
        din.markSourceSide(S, inSource);
        int ones = 0;
        for (int i = 0; i < n; i++) {
            if (inSource[i]) ones++;
        }
        vertexSum += ((long long)ones) << b;
    }

    printf("%lld\n%lld\n", graphValue, vertexSum);
    return 0;
}
