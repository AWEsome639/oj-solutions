#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int n, m;
vector<int> g[MAXN];
int par[MAXN], dep[MAXN], siz[MAXN], heavy[MAXN], head[MAXN], pos[MAXN];
int dfn = 0;

long long ksum[MAXN * 4], tsum[MAXN * 4];
long long la[MAXN * 4], lm[MAXN * 4], lb[MAXN * 4];

int dfs1(int u, int p) {
    par[u] = p;
    siz[u] = 1;
    int mx = 0;
    heavy[u] = 0;
    for (int v : g[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1;
        int s = dfs1(v, u);
        siz[u] += s;
        if (s > mx) { mx = s; heavy[u] = v; }
    }
    return siz[u];
}

void dfs2(int u, int h) {
    head[u] = h;
    pos[u] = ++dfn;
    if (heavy[u]) dfs2(heavy[u], h);
    for (int v : g[u]) {
        if (v == par[u] || v == heavy[u]) continue;
        dfs2(v, v);
    }
}

void apply(int o, int l, int r, long long a, long long mm, long long b) {
    int len = r - l + 1;
    tsum[o] = (tsum[o] + mm * ksum[o] + b * len);
    ksum[o] = (ksum[o] + a * len);
    lb[o] = lb[o] + b + mm * la[o];
    la[o] = la[o] + a;
    lm[o] = lm[o] + mm;
}

void push(int o, int l, int r) {
    if (la[o] == 0 && lm[o] == 0 && lb[o] == 0) return;
    int mid = (l + r) >> 1;
    apply(o << 1, l, mid, la[o], lm[o], lb[o]);
    apply(o << 1 | 1, mid + 1, r, la[o], lm[o], lb[o]);
    la[o] = lm[o] = lb[o] = 0;
}

void addK(int o, int l, int r, int ql, int qr, long long d) {
    if (ql <= l && r <= qr) { apply(o, l, r, d, 0, 0); return; }
    push(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) addK(o << 1, l, mid, ql, qr, d);
    if (qr > mid) addK(o << 1 | 1, mid + 1, r, ql, qr, d);
    ksum[o] = ksum[o << 1] + ksum[o << 1 | 1];
    tsum[o] = tsum[o << 1] + tsum[o << 1 | 1];
}

void mulT(int o, int l, int r, int ql, int qr, long long d) {
    if (ql <= l && r <= qr) { apply(o, l, r, 0, d, 0); return; }
    push(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) mulT(o << 1, l, mid, ql, qr, d);
    if (qr > mid) mulT(o << 1 | 1, mid + 1, r, ql, qr, d);
    ksum[o] = ksum[o << 1] + ksum[o << 1 | 1];
    tsum[o] = tsum[o << 1] + tsum[o << 1 | 1];
}

long long query(int o, int l, int r, int p) {
    if (l == r) return tsum[o];
    push(o, l, r);
    int mid = (l + r) >> 1;
    if (p <= mid) return query(o << 1, l, mid, p);
    return query(o << 1 | 1, mid + 1, r, p);
}

void pathAdd(int x, long long d) {
    while (head[x] != head[1]) {
        addK(1, 1, n, pos[head[x]], pos[x], d);
        x = par[head[x]];
    }
    addK(1, 1, n, pos[1], pos[x], d);
}

void pathMul(int x, long long d) {
    while (head[x] != head[1]) {
        mulT(1, 1, n, pos[head[x]], pos[x], d);
        x = par[head[x]];
    }
    mulT(1, 1, n, pos[1], pos[x], d);
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    scanf("%d", &m);
    while (m--) {
        int op, x;
        long long d;
        scanf("%d %d", &op, &x);
        if (op == 1) { scanf("%lld", &d); pathAdd(x, d); }
        else if (op == 2) { scanf("%lld", &d); pathMul(x, d); }
        else printf("%lld\n", query(1, 1, n, pos[x]));
    }
    return 0;
}

// Time: O((n+m) log^2 n), Memory: O(n)
