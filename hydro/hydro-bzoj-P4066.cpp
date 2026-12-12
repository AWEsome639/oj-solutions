#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200010;
static const double ALPHA = 0.75;

static int ch0[MAXN], ch1[MAXN], szn[MAXN];
static int pxa[MAXN], pya[MAXN];
static long long val[MAXN], sub[MAXN];
static int mnx[MAXN], mxx[MAXN], mny[MAXN], mxy[MAXN];
static int tot = 0, root = 0;

static char inbuf[1 << 19];
static int inlen = 0, inpos = 0;

static int gc() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return (unsigned char)inbuf[inpos++];
}

static const int NOVAL = 1 << 30;

static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return NOVAL;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return (int)(sgn * v);
}

static void initNull() {
    szn[0] = 0; sub[0] = 0; ch0[0] = ch1[0] = 0;
    mnx[0] = mny[0] = 1 << 30;
    mxx[0] = mxy[0] = -(1 << 30);
    val[0] = 0; pxa[0] = pya[0] = 0;
}

static inline void pull(int u) {
    int l = ch0[u], r = ch1[u];
    szn[u] = szn[l] + szn[r] + 1;
    sub[u] = sub[l] + sub[r] + val[u];
    int a = pxa[u], b = pya[u];
    mnx[u] = min(a, min(mnx[l], mnx[r]));
    mxx[u] = max(a, max(mxx[l], mxx[r]));
    mny[u] = min(b, min(mny[l], mny[r]));
    mxy[u] = max(b, max(mxy[l], mxy[r]));
}

static int stk[MAXN];

static void collect(int u, int &n) {
    if (!u) return;
    stk[n++] = u;
    collect(ch0[u], n);
    collect(ch1[u], n);
}

static int build(int l, int r, int dim) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    if (dim == 0) {
        nth_element(stk + l, stk + mid, stk + r + 1,
                    [](int a, int b) { return pxa[a] < pxa[b]; });
    } else {
        nth_element(stk + l, stk + mid, stk + r + 1,
                    [](int a, int b) { return pya[a] < pya[b]; });
    }
    int u = stk[mid];
    ch0[u] = build(l, mid - 1, dim ^ 1);
    ch1[u] = build(mid + 1, r, dim ^ 1);
    pull(u);
    return u;
}

static int rebuild(int u, int dim) {
    int n = 0;
    collect(u, n);
    return build(0, n - 1, dim);
}

static int ins(int u, int x, int y, long long v, int dim) {
    if (!u) {
        int w = ++tot;
        pxa[w] = mnx[w] = mxx[w] = x;
        pya[w] = mny[w] = mxy[w] = y;
        val[w] = v; sub[w] = v; szn[w] = 1;
        ch0[w] = ch1[w] = 0;
        return w;
    }
    if (dim == 0 ? (x < pxa[u]) : (y < pya[u])) ch0[u] = ins(ch0[u], x, y, v, dim ^ 1);
    else ch1[u] = ins(ch1[u], x, y, v, dim ^ 1);
    pull(u);
    if ((double)szn[ch0[u]] > ALPHA * (double)szn[u] ||
        (double)szn[ch1[u]] > ALPHA * (double)szn[u]) {
        return rebuild(u, dim);
    }
    return u;
}

static long long qry(int u, int x1, int y1, int x2, int y2) {
    if (!u) return 0;
    if (mxx[u] < x1 || mnx[u] > x2 || mxy[u] < y1 || mny[u] > y2) return 0;
    if (x1 <= mnx[u] && mxx[u] <= x2 && y1 <= mny[u] && mxy[u] <= y2) return sub[u];
    long long res = 0;
    if (x1 <= pxa[u] && pxa[u] <= x2 && y1 <= pya[u] && pya[u] <= y2) res += val[u];
    res += qry(ch0[u], x1, y1, x2, y2);
    res += qry(ch1[u], x1, y1, x2, y2);
    return res;
}

int main() {
    initNull();
    int N = readInt();
    if (N == NOVAL) return 0;
    long long last = 0;
    for (;;) {
        int op = readInt();
        if (op == NOVAL) break;
        if (op == 3) break;
        if (op == 1) {
            int x = readInt(), y = readInt();
            int A = readInt();
            x = (int)((long long)x ^ last);
            y = (int)((long long)y ^ last);
            long long v = (long long)((long long)A ^ last);
            root = ins(root, x, y, v, 0);
        } else if (op == 2) {
            int x1 = readInt(), y1 = readInt(), x2 = readInt(), y2 = readInt();
            x1 = (int)((long long)x1 ^ last);
            y1 = (int)((long long)y1 ^ last);
            x2 = (int)((long long)x2 ^ last);
            y2 = (int)((long long)y2 ^ last);
            if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
            if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
            long long ans = qry(root, x1, y1, x2, y2);
            printf("%lld\n", ans);
            last = ans;
        } else {
            break;
        }
    }
    return 0;
}
