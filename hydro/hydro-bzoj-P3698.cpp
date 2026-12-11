#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/* Every input number has at most one decimal place, so we store it as x*10. */
static ll floorDiv10(ll v) {          /* floor(v/10) */
    if (v >= 0) return v / 10;
    return -((-v + 9) / 10);
}
static ll ceilDiv10(ll v) { return -floorDiv10(-v); }

static ll parse10(const string &s) {  /* "123.4" -> 1234 ; "-0.5" -> -5 */
    size_t i = 0; bool neg = false;
    if (i < s.size() && (s[i] == '-' || s[i] == '+')) { neg = (s[i] == '-'); ++i; }
    ll ip = 0, fp = 0;
    while (i < s.size() && isdigit((unsigned char)s[i])) { ip = ip * 10 + (s[i] - '0'); ++i; }
    if (i < s.size() && s[i] == '.') {
        ++i;
        int cnt = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            if (cnt < 1) { fp = s[i] - '0'; ++cnt; }   /* at most one decimal place */
            ++i;
        }
    }
    ll v = ip * 10 + fp;
    return neg ? -v : v;
}

struct Dinic {
    struct Edge { int to; ll cap; int rev; };
    vector<vector<Edge> > g;
    vector<int> lv, it;
    int n;
    Dinic(int n = 0) : n(n), g(n), lv(n), it(n) {}
    void addEdge(int u, int v, ll c) {
        g[u].push_back((Edge){v, c, (int)g[v].size()});
        g[v].push_back((Edge){u, 0, (int)g[u].size() - 1});
    }
    bool bfs(int s, int t) {
        fill(lv.begin(), lv.end(), -1);
        queue<int> q;
        lv[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t k = 0; k < g[u].size(); ++k) {
                const Edge &e = g[u][k];
                if (e.cap > 0 && lv[e.to] < 0) { lv[e.to] = lv[u] + 1; q.push(e.to); }
            }
        }
        return lv[t] >= 0;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap > 0 && lv[e.to] == lv[u] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (true) {
                ll f = dfs(s, t, (ll)1 << 60);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<ll> a((size_t)N * N);
    for (int i = 0; i < N * N; ++i) { string s; if (!(cin >> s)) return 0; a[i] = parse10(s); }

    if (N == 1) { printf("0\n"); return 0; }

    const int M = N - 1;
    vector<ll> rowF(M, 0), colF(M, 0);
    ll sumF = 0;
    for (int i = 0; i < M; ++i)
        for (int j = 0; j < M; ++j) {
            ll v = floorDiv10(a[(size_t)i * N + j]);
            rowF[i] += v; colF[j] += v; sumF += v;
        }

    /* node ids */
    const int S = 0, baseR = 1, baseC = 1 + M, T = 1 + 2 * M, SS = T + 1, TT = T + 2, tot = TT + 1;
    Dinic din(tot);
    vector<ll> dd(tot, 0);
    vector<ll> loR(M), hiR(M), loC(M), hiC(M);

    for (int i = 0; i < M; ++i) {
        ll lo = floorDiv10(a[(size_t)i * N + M]) - rowF[i];
        ll hi = ceilDiv10(a[(size_t)i * N + M]) - rowF[i];
        if (lo < 0) lo = 0;
        if (hi > M) hi = M;
        if (hi < lo) hi = lo;
        loR[i] = lo; hiR[i] = hi;
    }
    for (int j = 0; j < M; ++j) {
        ll lo = floorDiv10(a[(size_t)M * N + j]) - colF[j];
        ll hi = ceilDiv10(a[(size_t)M * N + j]) - colF[j];
        if (lo < 0) lo = 0;
        if (hi > M) hi = M;
        if (hi < lo) hi = lo;
        loC[j] = lo; hiC[j] = hi;
    }

    const ll INF = (ll)1e9;
    for (int i = 0; i < M; ++i) {                    /* S -> row i : [loR, hiR] */
        din.addEdge(S, baseR + i, hiR[i] - loR[i]);
        dd[S] -= loR[i]; dd[baseR + i] += loR[i];
    }
    for (int i = 0; i < M; ++i)                      /* row i -> col j : [0,1] */
        for (int j = 0; j < M; ++j)
            din.addEdge(baseR + i, baseC + j, 1);
    for (int j = 0; j < M; ++j) {                    /* col j -> T : [loC, hiC] */
        din.addEdge(baseC + j, T, hiC[j] - loC[j]);
        dd[baseC + j] -= loC[j]; dd[T] += loC[j];
    }
    int tsEdge = (int)din.g[T].size();
    din.addEdge(T, S, INF);                         /* circulation edge */

    ll need = 0;
    for (int v = 0; v < tot; ++v) {
        if (dd[v] > 0) { din.addEdge(SS, v, dd[v]); need += dd[v]; }
        else if (dd[v] < 0) din.addEdge(v, TT, -dd[v]);
    }
    ll f1 = din.maxflow(SS, TT);
    if (f1 < need) { printf("No\n"); return 0; }

    ll used = INF - din.g[T][tsEdge].cap;           /* feasible S->T flow */
    din.g[T][tsEdge].cap = 0;
    din.g[S][din.g[T][tsEdge].rev].cap = 0;         /* drop the T->S edge */
    ll f2 = din.maxflow(S, T);                      /* push more: max flow */

    ll ones = used + f2;                            /* max number of ceil-choices */
    ll ans = 3 * (sumF + ones);                     /* block + last column + last row */
    printf("%lld\n", ans);
    return 0;
}
