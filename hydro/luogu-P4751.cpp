#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;
static const int MAXE = 2000005;
static const int NEG = -1000000000;

struct Mat {
    int a00, a01, a10, a11;
};

int n, m;
int w[MAXN];
int head[MAXN], to[MAXE], nxt[MAXE], ecnt;
int fa[MAXN], sz[MAXN], heavy[MAXN];
int top[MAXN], dfn[MAXN], rev[MAXN];
int lc[MAXN], rc[MAXN], par[MAXN];
int f0[MAXN], f1[MAXN];
int wt[MAXN], pref[MAXN];
int order[MAXN];
Mat prod[MAXN];

inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

inline void pull(int u) {
    int g0 = f0[u], g1 = f1[u];
    int l = lc[u], r = rc[u];

    if (l) {
        Mat A = prod[l];
        Mat T;

        int x1 = A.a00 + g0, x2 = A.a01 + g1;
        T.a00 = x1 > x2 ? x1 : x2;
        T.a01 = A.a00 + g0;

        x1 = A.a10 + g0;
        x2 = A.a11 + g1;
        T.a10 = x1 > x2 ? x1 : x2;
        T.a11 = A.a10 + g0;

        if (r) {
            Mat B = prod[r];
            Mat C;

            x1 = T.a00 + B.a00;
            x2 = T.a01 + B.a10;
            C.a00 = x1 > x2 ? x1 : x2;

            x1 = T.a00 + B.a01;
            x2 = T.a01 + B.a11;
            C.a01 = x1 > x2 ? x1 : x2;

            x1 = T.a10 + B.a00;
            x2 = T.a11 + B.a10;
            C.a10 = x1 > x2 ? x1 : x2;

            x1 = T.a10 + B.a01;
            x2 = T.a11 + B.a11;
            C.a11 = x1 > x2 ? x1 : x2;

            prod[u] = C;
        } else {
            prod[u] = T;
        }
    } else {
        if (r) {
            Mat B = prod[r];
            Mat C;

            int m0 = B.a00 > B.a10 ? B.a00 : B.a10;
            int m1 = B.a01 > B.a11 ? B.a01 : B.a11;

            C.a00 = g0 + m0;
            C.a01 = g0 + m1;
            C.a10 = g1 + B.a00;
            C.a11 = g1 + B.a01;

            prod[u] = C;
        } else {
            prod[u].a00 = g0;
            prod[u].a01 = g0;
            prod[u].a10 = g1;
            prod[u].a11 = NEG;
        }
    }
}

int build(int l, int r) {
    if (l > r) return 0;

    int total = pref[r] - pref[l - 1];
    int mid = l, acc = 0;

    while (mid <= r) {
        int u = rev[mid];
        int wu = wt[u];
        if ((acc + wu) * 2 >= total) break;
        acc += wu;
        ++mid;
    }

    int u = rev[mid];
    int L = build(l, mid - 1);
    int R = build(mid + 1, r);

    lc[u] = L;
    rc[u] = R;
    if (L) par[L] = u;
    if (R) par[R] = u;

    pull(u);
    return u;
}

namespace FastIO {
    const int BUFSIZE = 1 << 20;
    char inbuf[BUFSIZE];
    int inlen = 0, inpos = 0;

    inline char getChar() {
        if (inpos == inlen) {
            inlen = (int)fread(inbuf, 1, BUFSIZE, stdin);
            inpos = 0;
            if (inlen == 0) return 0;
        }
        return inbuf[inpos++];
    }

    template <class T>
    inline bool readInt(T &x) {
        char c = getChar();
        while (c <= ' ') {
            if (!c) return false;
            c = getChar();
        }

        T sign = 1;
        if (c == '-') {
            sign = -1;
            c = getChar();
        }

        x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        x *= sign;
        return true;
    }

    char outbuf[BUFSIZE];
    int outpos = 0;

    inline void flushOut() {
        if (outpos) {
            fwrite(outbuf, 1, outpos, stdout);
            outpos = 0;
        }
    }

    inline void writeInt(int x) {
        if (x == 0) {
            if (outpos + 1 >= BUFSIZE) flushOut();
            outbuf[outpos++] = '0';
            outbuf[outpos++] = '\n';
            return;
        }

        if (x < 0) {
            if (outpos + 1 >= BUFSIZE) flushOut();
            outbuf[outpos++] = '-';
            x = -x;
        }

        char s[16];
        int t = 0;
        while (x) {
            s[t++] = char('0' + x % 10);
            x /= 10;
        }

        if (outpos + t + 1 >= BUFSIZE) flushOut();
        while (t) outbuf[outpos++] = s[--t];
        outbuf[outpos++] = '\n';
    }
}

int main() {
    FastIO::readInt(n);
    FastIO::readInt(m);

    for (int i = 1; i <= n; ++i) FastIO::readInt(w[i]);

    for (int i = 1; i < n; ++i) {
        int u, v;
        FastIO::readInt(u);
        FastIO::readInt(v);
        addEdge(u, v);
        addEdge(v, u);
    }

    int qn = 0;
    order[qn++] = 1;
    fa[1] = 0;

    for (int i = 0; i < qn; ++i) {
        int u = order[i];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == fa[u]) continue;
            fa[v] = u;
            order[qn++] = v;
        }
    }

    for (int i = 1; i <= n; ++i) {
        sz[i] = 1;
        heavy[i] = 0;
    }

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i], p = fa[u];
        if (p) {
            sz[p] += sz[u];
            if (!heavy[p] || sz[u] > sz[heavy[p]]) heavy[p] = u;
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        int a = 0, b = w[u];

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (fa[v] == u) {
                a += f0[v] > f1[v] ? f0[v] : f1[v];
                b += f0[v];
            }
        }

        f0[u] = a;
        f1[u] = b;
    }

    for (int i = 0; i < n; ++i) {
        int u = order[i];
        int h = heavy[u];
        int a = f0[u], b = f1[u];

        if (h) {
            a -= f0[h] > f1[h] ? f0[h] : f1[h];
            b -= f0[h];
        }

        f0[u] = a;
        f1[u] = b;
    }

    int timer = 0;

    for (int u = 1; u <= n; ++u) {
        if (fa[u] == 0 || heavy[fa[u]] != u) {
            for (int v = u; v; v = heavy[v]) {
                dfn[v] = ++timer;
                rev[timer] = v;
                top[v] = u;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        int u = rev[i];
        wt[u] = sz[u] - sz[heavy[u]];
        pref[i] = pref[i - 1] + wt[u];
    }

    for (int u = 1; u <= n; ++u) {
        if (fa[u] == 0 || heavy[fa[u]] != u) {
            int tail = u;
            while (heavy[tail]) tail = heavy[tail];

            int r = build(dfn[u], dfn[tail]);
            par[r] = fa[u];
        }
    }

    int lastans = 0;

    for (int i = 1; i <= m; ++i) {
        int x, y;
        FastIO::readInt(x);
        FastIO::readInt(y);

        if (i > 1) x ^= lastans;

        int delta = y - w[x];
        w[x] = y;
        f1[x] += delta;

        int u = x;

        while (true) {
            int r = u;
            while (par[r] && top[par[r]] == top[r]) r = par[r];

            int old0 = prod[r].a00;
            int old1 = prod[r].a10;

            int cur = u;
            while (true) {
                pull(cur);
                if (cur == r) break;
                cur = par[cur];
            }

            int new0 = prod[r].a00;
            int new1 = prod[r].a10;
            int p = par[r];

            if (!p) {
                lastans = new0 > new1 ? new0 : new1;
                break;
            }

            int oldmax = old0 > old1 ? old0 : old1;
            int newmax = new0 > new1 ? new0 : new1;

            f0[p] += newmax - oldmax;
            f1[p] += new0 - old0;
            u = p;
        }

        FastIO::writeInt(lastans);
    }

    FastIO::flushOut();
    return 0;
}
