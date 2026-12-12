#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int n, q;
int eh[MAXN], en[2 * MAXN], ev[2 * MAXN], ecnt;

void addEdge(int u, int v) {
    ev[++ecnt] = v; en[ecnt] = eh[u]; eh[u] = ecnt;
}

int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int top[MAXN], pos[MAXN], nodeAt[MAXN];
int ord[MAXN], on;

int stkA[MAXN], stkB[MAXN];

int mx[4 * MAXN];

void segUpd(int o, int l, int r, int p, int v) {
    if (l == r) { mx[o] = v; return; }
    int m = (l + r) >> 1;
    if (p <= m) segUpd(o << 1, l, m, p, v);
    else segUpd(o << 1 | 1, m + 1, r, p, v);
    mx[o] = mx[o << 1] > mx[o << 1 | 1] ? mx[o << 1] : mx[o << 1 | 1];
}

int segQry(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[o];
    int m = (l + r) >> 1;
    int res = 0, t;
    if (ql <= m) { t = segQry(o << 1, l, m, ql, qr); if (t > res) res = t; }
    if (qr > m) { t = segQry(o << 1 | 1, m + 1, r, ql, qr); if (t > res) res = t; }
    return res;
}

static inline int readInt() {
    int c = getchar();
    while (c != EOF && (c < '0' || c > '9')) c = getchar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

static inline char readOp() {
    int c = getchar();
    while (c != EOF && c != 'C' && c != 'Q') c = getchar();
    return (char)c;
}

int main() {
    n = readInt(); q = readInt();
    if (n <= 0) return 0;          /* empty input / EOF: bail out (no OOB, no infinite loop) */
    if (q < 0) q = 0;
    for (int i = 1; i < n; i++) {
        int u = readInt(), v = readInt();
        addEdge(u, v); addEdge(v, u);
    }

    /* ---- iterative DFS: parent / depth / preorder ---- */
    {
        static int vis[MAXN];
        int tp = 0;
        stkA[tp++] = 1; vis[1] = 1; par[1] = 0; dep[1] = 1;
        on = 0;
        while (tp) {
            int u = stkA[--tp];
            ord[on++] = u;
            for (int e = eh[u]; e; e = en[e]) {
                int v = ev[e];
                if (!vis[v]) { vis[v] = 1; par[v] = u; dep[v] = dep[u] + 1; stkA[tp++] = v; }
            }
        }
    }

    /* ---- subtree size + heavy child ---- */
    for (int i = 1; i <= n; i++) { sz[i] = 1; heavy[i] = 0; }
    sz[0] = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = ord[i], p = par[u];
        if (p) {
            sz[p] += sz[u];
            if (sz[u] > sz[heavy[p]]) heavy[p] = u;
        }
    }

    /* ---- HLD: heavy chains numbered contiguously (pos increases with depth) ---- */
    {
        int cur = 0, tp = 0;
        stkA[tp] = 1; stkB[tp] = 1; tp++;
        while (tp) {
            --tp;
            int u = stkA[tp], hd = stkB[tp];
            for (int x = u; x; x = heavy[x]) {
                top[x] = hd; pos[x] = ++cur; nodeAt[cur] = x;
                for (int e = eh[x]; e; e = en[e]) {
                    int v = ev[e];
                    if (v != par[x] && v != heavy[x]) { stkA[tp] = v; stkB[tp] = v; tp++; }
                }
            }
        }
    }

    /* ---- initially only root 1 is marked ---- */
    for (int i = 0; i < 4 * MAXN; i++) mx[i] = 0;
    segUpd(1, 1, n, pos[1], pos[1]);

    string out;
    out.reserve((size_t)q * 7 + 16);
    char buf[24];

    for (int i = 0; i < q; i++) {
        char op = readOp();
        int x = readInt();
        if (op == 'C') {
            segUpd(1, 1, n, pos[x], pos[x]);
        } else {
            int ans = 1;
            int u = x;
            while (u) {
                int hd = top[u];
                int r = segQry(1, 1, n, pos[hd], pos[u]);
                if (r) { ans = nodeAt[r]; break; }
                u = par[hd];
            }
            int len = 0;
            if (ans == 0) buf[len++] = '0';
            while (ans) { buf[len++] = (char)('0' + ans % 10); ans /= 10; }
            while (len) out.push_back(buf[--len]);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
