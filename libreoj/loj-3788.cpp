#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

static const ll INFLL = (ll)4e18;
static const ld INF_CAP = 1e9L;
static const ld EPS = 1e-12L;

struct Dinic {
    struct E { int to, rev; ld cap; };
    vector<vector<E> > g;
    vector<int> level, it;
    Dinic(int N) : g(N), level(N), it(N) {}
    void add(int u, int v, ld c) {
        E a; a.to = v; a.rev = (int)g[v].size(); a.cap = c;
        E b; b.to = u; b.rev = (int)g[u].size(); b.cap = 0;
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); ++i) {
                const E &e = g[u][i];
                if (e.cap > EPS && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    ld dfs(int u, int t, ld f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            E &e = g[u][i];
            if (e.cap > EPS && level[e.to] == level[u] + 1) {
                ld d = dfs(e.to, t, min(f, e.cap));
                if (d > EPS) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    ld maxflow(int s, int t) {
        ld flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            ld f;
            while ((f = dfs(s, t, INF_CAP * 10)) > EPS) flow += f;
        }
        return flow;
    }
};

struct FastInput {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int pos, len;
    FastInput() : pos(0), len(0) {}
    inline char getch() {
        if (pos >= len) {
            len = (int)fread(buf, 1, BUFSIZE, stdin);
            pos = 0;
            if (len <= 0) return 0;
        }
        return buf[pos++];
    }
    template <class T>
    bool readInt(T &out) {
        char c;
        do {
            c = getch();
            if (!c) return false;
        } while (c <= ' ');
        T val = 0;
        while (c >= '0' && c <= '9') {
            val = val * 10 + (c - '0');
            c = getch();
        }
        out = val;
        return true;
    }
};

int n, m, m1, n1;
int SRC;                       // source = node n, in topological index space
vector<int> start_, eto_, et_, es_;   // CSR by topological order
static const int WORDS = 3;    // n1 < 161 => 3 * 64 bits
vector<array<unsigned long long, WORDS> > mask_;

vector<ll> val_, pT_, pS_;
vector<int> ostart_, onxt_, oto_, ot_, os_;
vector<int> targetPos;

// minimum ratio (sum t)/(sum s) of a path from node n to entrance `entrance`
ld minRatioPath(int entrance) {
    int word = (entrance - 1) >> 6;
    unsigned long long bit = 1ULL << ((entrance - 1) & 63);
    if (!(mask_[SRC][word] & bit)) return -1;
    int target = targetPos[entrance];

    ll Tp = 0, Sp = 1; // current lambda = Tp / Sp
    ll ansT = 0, ansS = 1;
    bool done = false;
    // Dinkelbach (Newton) iterations, exact integer comparisons
    for (int it = 0; it < 50; ++it) {
        for (int v = 0; v < n; ++v) val_[v] = INFLL;
        val_[SRC] = 0;
        pT_[SRC] = 0;
        pS_[SRC] = 0;
        for (int u = 0; u < n; ++u) {
            ll du = val_[u];
            if (du == INFLL) continue;
            for (int e = start_[u]; e < start_[u + 1]; ++e) {
                int v = eto_[e];
                if (!(mask_[v][word] & bit)) continue;
                ll cand = du + (ll)et_[e] * Sp - (ll)es_[e] * Tp;
                if (cand < val_[v]) {
                    val_[v] = cand;
                    pT_[v] = pT_[u] + et_[e];
                    pS_[v] = pS_[u] + es_[e];
                }
            }
        }
        if (val_[target] == INFLL) return -1;
        ansT = pT_[target];
        ansS = pS_[target];
        if (val_[target] == 0) { done = true; break; }
        Tp = ansT;
        Sp = ansS;
    }
    if (done) return (ld)ansT / (ld)ansS;
    // safety net (never needed in practice): binary search with floating DP
    ld lo = 0, hi = 10;
    vector<ld> dv(n);
    for (int it = 0; it < 80; ++it) {
        ld mid = (lo + hi) / 2;
        for (int v = 0; v < n; ++v) dv[v] = 1e30L;
        dv[SRC] = 0;
        for (int u = 0; u < n; ++u) {
            if (dv[u] >= 1e29L) continue;
            for (int e = start_[u]; e < start_[u + 1]; ++e) {
                int v = eto_[e];
                if (!(mask_[v][word] & bit)) continue;
                ld nd = dv[u] + (ld)et_[e] - mid * (ld)es_[e];
                if (nd < dv[v]) dv[v] = nd;
            }
        }
        if (dv[target] <= 0) hi = mid; else lo = mid;
    }
    return (lo + hi) / 2;
}

int main() {
    FastInput in;
    if (!in.readInt(n)) return 0;
    in.readInt(m);
    ostart_.assign(n + 1, -1);
    onxt_.resize(m);
    oto_.resize(m);
    ot_.resize(m);
    os_.resize(m);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b, t, s;
        in.readInt(a); in.readInt(b); in.readInt(t); in.readInt(s);
        oto_[i] = b;
        ot_[i] = t;
        os_[i] = s;
        onxt_[i] = ostart_[a];
        ostart_[a] = i;
        indeg[b]++;
    }
    in.readInt(m1);
    in.readInt(n1);

    // Kahn topological order
    vector<int> topo;
    topo.reserve(n);
    {
        queue<int> q;
        for (int i = 1; i <= n; ++i) if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            topo.push_back(u);
            for (int e = ostart_[u]; e != -1; e = onxt_[e]) {
                if (--indeg[oto_[e]] == 0) q.push(oto_[e]);
            }
        }
    }
    vector<int> pos(n + 1, -1);
    for (int i = 0; i < (int)topo.size(); ++i) pos[topo[i]] = i;
    SRC = pos[n];
    targetPos.assign(n1 + 1, 0);
    for (int i = 1; i <= n1; ++i) targetPos[i] = pos[i];

    // CSR by topological index
    start_.assign(n + 1, 0);
    for (int u = 1; u <= n; ++u) {
        int pu = pos[u];
        if (pu < 0) continue;
        for (int e = ostart_[u]; e != -1; e = onxt_[e]) start_[pu + 1]++;
    }
    for (int i = 0; i < n; ++i) start_[i + 1] += start_[i];
    eto_.resize(m); et_.resize(m); es_.resize(m);
    {
        vector<int> cur(start_.begin(), start_.end());
        for (int u = 1; u <= n; ++u) {
            int pu = pos[u];
            if (pu < 0) continue;
            for (int e = ostart_[u]; e != -1; e = onxt_[e]) {
                int idx = cur[pu]++;
                eto_[idx] = pos[oto_[e]];
                et_[idx] = ot_[e];
                es_[idx] = os_[e];
            }
        }
    }

    // reachable-entrance bitmasks over topological indices (reverse order)
    mask_.assign(n, array<unsigned long long, WORDS>());
    for (int i = 0; i < n; ++i) for (int k = 0; k < WORDS; ++k) mask_[i][k] = 0ULL;
    for (int i = n - 1; i >= 0; --i) {
        int orig = topo[i];
        if (orig >= 1 && orig <= n1) mask_[i][(orig - 1) >> 6] |= 1ULL << ((orig - 1) & 63);
        for (int e = start_[i]; e < start_[i + 1]; ++e) {
            int v = eto_[e];
            for (int k = 0; k < WORDS; ++k) mask_[i][k] |= mask_[v][k];
        }
    }

    val_.assign(n, INFLL);
    pT_.assign(n, 0);
    pS_.assign(n, 0);

    vector<ld> weight(n1 + 1, INF_CAP);
    for (int i = 1; i <= n1; ++i) {
        ld r = minRatioPath(i);
        if (r >= 0) weight[i] = r;
    }

    // minimum weight vertex cover of the bipartite cavity graph
    int S = 0, T = n1 + 1;
    Dinic din(T + 1);
    for (int i = 1; i <= n1; ++i) {
        if (i & 1) din.add(S, i, weight[i]);
        else din.add(i, T, weight[i]);
    }
    vector<vector<char> > seen(n1 + 1, vector<char>(n1 + 1, 0));
    for (int i = 0; i < m1; ++i) {
        int u, v;
        in.readInt(u); in.readInt(v);
        if ((u & 1) == 0) swap(u, v);
        if (seen[u][v]) continue;
        seen[u][v] = 1;
        din.add(u, v, INF_CAP);
    }
    ld flow = din.maxflow(S, T);
    if (flow > INF_CAP / 2) {
        printf("-1\n");
    } else {
        // round half up to 1 decimal (printf's %.1Lf uses round-half-even on exact ties)
        long long r10 = (long long)(flow * 10.0L + 0.5L + 1e-9L);
        printf("%lld.%lld\n", r10 / 10, r10 % 10);
    }
    return 0;
}
