#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
struct Dinic {
    struct E { int to; long long cap; int rev; };
    int n;
    vector<vector<E>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, long long cap) {
        E a{v, cap, (int)g[v].size()};
        E b{u, 0, (int)g[u].size()};
        g[u].push_back(a); g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : g[u]) if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[u] + 1; q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = it[u]; i < (int)g[u].size(); i++) {
            E& e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) { e.cap -= got; g[e.to][e.rev].cap += got; return got; }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (true) {
                long long f = dfs(s, t, (long long)4e18);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};
int N;
long long wt[45];
ull adjm[45];
int SPLIT;
ull lowMask;
vector<long long> wLow, wHigh;
inline long long wsum(ull mask) {
    return wLow[mask & lowMask] + wHigh[mask >> SPLIT];
}
long long curBest;
void dfsBB(ull cand, long long cur) {
    if (cur > curBest) curBest = cur;
    if (!cand) return;
    long long ws = wsum(cand);
    if (cur + ws <= curBest) return;
    // upper bound: partition vertices greedily into edges (and singletons); at most one endpoint per edge
    long long save = 0;
    ull rem = cand;
    while (rem) {
        int v = __builtin_ctzll(rem); rem &= rem - 1;
        ull nb = adjm[v] & rem;
        if (nb) {
            int u = __builtin_ctzll(nb); rem &= ~(1ULL << u);
            save += wt[v] < wt[u] ? wt[v] : wt[u];
        }
    }
    if (cur + ws - save <= curBest) return;
    int v = -1, bd = -1;
    ull tmp = cand;
    while (tmp) {
        int b = __builtin_ctzll(tmp); tmp &= tmp - 1;
        int d = __builtin_popcountll(adjm[b] & cand);
        if (d > bd || (d == bd && (v == -1 || wt[b] > wt[v]))) { bd = d; v = b; }
    }
    ull bit = 1ULL << v;
    dfsBB(cand & ~adjm[v] & ~bit, cur + wt[v]);
    dfsBB(cand & ~bit, cur);
}
unordered_map<ull, long long> compMemo;
long long solveTree(ull mask, int c) {
    int root = __builtin_ctzll(mask);
    static int par[45];
    for (int i = 0; i < N; i++) par[i] = -2;
    vector<int> order; order.reserve(c);
    par[root] = -1;
    vector<int> st; st.push_back(root);
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        ull nb = adjm[u] & mask;
        while (nb) {
            int v = __builtin_ctzll(nb); nb &= nb - 1;
            if (par[v] == -2) { par[v] = u; st.push_back(v); }
        }
    }
    static long long dp0[45], dp1[45];
    for (int idx = (int)order.size() - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long a0 = 0, a1 = wt[u];
        ull nb = adjm[u] & mask;
        while (nb) {
            int v = __builtin_ctzll(nb); nb &= nb - 1;
            if (par[v] == u) {
                a0 += max(dp0[v], dp1[v]);
                a1 += dp0[v];
            }
        }
        dp0[u] = a0; dp1[u] = a1;
    }
    return max(dp0[root], dp1[root]);
}
long long solveComp(ull mask) {
    if (!mask) return 0;
    auto it = compMemo.find(mask);
    if (it != compMemo.end()) return it->second;
    int c = __builtin_popcountll(mask);
    if (c == 1) {
        long long r = wt[__builtin_ctzll(mask)];
        compMemo[mask] = r; return r;
    }
    int ecount = 0;
    ull tmp = mask;
    while (tmp) {
        int b = __builtin_ctzll(tmp); tmp &= tmp - 1;
        ecount += __builtin_popcountll(adjm[b] & mask);
    }
    ecount /= 2;
    long long res;
    if (ecount == c - 1) {
        res = solveTree(mask, c);
    } else {
        // bipartite check
        static int color[45];
        for (int i = 0; i < N; i++) color[i] = -1;
        int start = __builtin_ctzll(mask);
        queue<int> q; q.push(start); color[start] = 0;
        bool bipart = true;
        while (!q.empty() && bipart) {
            int u = q.front(); q.pop();
            ull nb = adjm[u] & mask;
            while (nb) {
                int v = __builtin_ctzll(nb); nb &= nb - 1;
                if (color[v] < 0) { color[v] = color[u] ^ 1; q.push(v); }
                else if (color[v] == color[u]) { bipart = false; break; }
            }
        }
        if (bipart) {
            int S = N, T = N + 1;
            Dinic din(N + 2);
            long long totalW = 0;
            ull t2 = mask;
            while (t2) {
                int u = __builtin_ctzll(t2); t2 &= t2 - 1;
                totalW += wt[u];
                if (color[u] == 0) din.addEdge(S, u, wt[u]);
                else din.addEdge(u, T, wt[u]);
            }
            ull t3 = mask;
            const long long INF = (long long)1e15;
            while (t3) {
                int u = __builtin_ctzll(t3); t3 &= t3 - 1;
                ull nb = adjm[u] & mask;
                if (color[u] == 0) {
                    while (nb) {
                        int v = __builtin_ctzll(nb); nb &= nb - 1;
                        if (color[v] == 1) din.addEdge(u, v, INF);
                    }
                }
            }
            long long cut = din.maxflow(S, T);
            res = totalW - cut;
        } else {
            curBest = 0;
            dfsBB(mask, 0);
            res = curBest;
        }
    }
    compMemo[mask] = res;
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int TT;
    if (!(cin >> TT)) return 0;
    for (int tc = 0; tc < TT; tc++) {
        int m;
        cin >> N >> m;
        for (int i = 0; i < N; i++) { cin >> wt[i]; adjm[i] = 0; }
        for (int i = 0; i < m; i++) {
            int u, v; cin >> u >> v;
            if (u != v) { adjm[u] |= 1ULL << v; adjm[v] |= 1ULL << u; }
        }
        SPLIT = N / 2;
        lowMask = (SPLIT == 64) ? ~0ULL : ((1ULL << SPLIT) - 1);
        wLow.assign(1 << SPLIT, 0);
        for (int mask = 1; mask < (1 << SPLIT); mask++) {
            int b = __builtin_ctz(mask);
            wLow[mask] = wLow[mask ^ (1 << b)] + wt[b];
        }
        int hsz = N - SPLIT;
        wHigh.assign(1 << hsz, 0);
        for (int mask = 1; mask < (1 << hsz); mask++) {
            int b = __builtin_ctz(mask);
            wHigh[mask] = wHigh[mask ^ (1 << b)] + wt[SPLIT + b];
        }
        compMemo.clear();
        int q; cin >> q;
        if (tc > 0) cout << '\n';
        for (int qi = 0; qi < q; qi++) {
            int k; cin >> k;
            ull s = 0;
            for (int j = 0; j < k; j++) { int v; cin >> v; s |= 1ULL << v; }
            long long total = 0;
            ull rem = s;
            while (rem) {
                int start = __builtin_ctzll(rem);
                ull frontier = 1ULL << start;
                rem &= ~frontier;
                ull comp = 0;
                while (frontier) {
                    comp |= frontier;
                    ull nxt = 0, t = frontier;
                    while (t) {
                        int b = __builtin_ctzll(t); t &= t - 1;
                        nxt |= adjm[b] & rem;
                    }
                    rem &= ~nxt;
                    frontier = nxt;
                }
                total += solveComp(comp);
            }
            cout << total << '\n';
        }
    }
    return 0;
}
