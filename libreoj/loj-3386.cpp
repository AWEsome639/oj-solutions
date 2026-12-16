#include <bits/stdc++.h>
using namespace std;

typedef __int128 i128;

static i128 gcd128(i128 a, i128 b) {
    while (b != 0) {
        i128 t = a % b;
        a = b;
        b = t;
    }
    return a;
}

struct Frac {
    i128 p, q; // p >= 0, q > 0
    Frac(i128 p_ = 0, i128 q_ = 1) : p(p_), q(q_) {}
};

static Frac addFrac(const Frac &a, const Frac &b) {
    if (a.p == 0) return b;
    if (b.p == 0) return a;
    i128 g = gcd128(a.q, b.q);
    i128 aq = a.q / g;
    i128 bq = b.q / g;
    i128 np = a.p * bq + b.p * aq;
    i128 nq = aq * b.q; // lcm(a.q, b.q)
    i128 d = gcd128(np, nq);
    np /= d;
    nq /= d;
    return Frac(np, nq);
}

static Frac divInt(const Frac &a, int d) {
    if (a.p == 0) return a;
    i128 nq = a.q * d;
    i128 g = gcd128(a.p, nq);
    return Frac(a.p / g, nq / g);
}

static void print128(i128 x) {
    if (x == 0) { putchar('0'); return; }
    char buf[64];
    int len = 0;
    while (x > 0) {
        buf[len++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (len--) putchar(buf[len]);
}

int main() {
    freopen("water.in", "r", stdin);
    freopen("water.out", "w", stdout);
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<int> > g(n + 1);
    vector<int> deg(n + 1, 0), indeg(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &deg[i]);
        g[i].resize(deg[i]);
        for (int j = 0; j < deg[i]; ++j) {
            scanf("%d", &g[i][j]);
            indeg[g[i][j]]++;
        }
    }
    vector<Frac> flow(n + 1);
    for (int i = 1; i <= n; ++i) flow[i] = Frac(0, 1);
    vector<int> q(n + 1);
    int qh = 0, qt = 0;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) {
            flow[i] = Frac(1, 1);
            q[qt++] = i;
        }
    }
    while (qh < qt) {
        int u = q[qh++];
        if (deg[u] == 0) continue;
        Frac share = divInt(flow[u], deg[u]);
        for (int j = 0; j < deg[u]; ++j) {
            int v = g[u][j];
            flow[v] = addFrac(flow[v], share);
            if (--indeg[v] == 0) q[qt++] = v;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 0) {
            print128(flow[i].p);
            putchar(' ');
            print128(flow[i].q);
            putchar('\n');
        }
    }
    return 0;
}
