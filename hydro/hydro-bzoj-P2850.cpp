#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 500005; /* statement bound is 5e4; keep 10x headroom */

struct Pt {
    ll x, y, h;
};

struct Node {
    ll x, y, h, sum;
    ll minx, maxx, miny, maxy;
    int l, r;
};

static Pt P[MAXN];
static Node nd[MAXN];
static int tot = 0;

/* read helpers: fast integer scanner (all inputs are integers) */
static char *inBuf;
static size_t inLen, inPos;

static bool readAll(FILE *f) {
    size_t cap = 1 << 20, len = 0;
    char *buf = (char *)malloc(cap);
    if (!buf) return false;
    for (;;) {
        if (len + 65536 > cap) {
            cap <<= 1;
            char *nb = (char *)realloc(buf, cap);
            if (!nb) { free(buf); return false; }
            buf = nb;
        }
        size_t got = fread(buf + len, 1, 65536, f);
        len += got;
        if (got < 65536) break;
    }
    inBuf = buf;
    inLen = len;
    inPos = 0;
    return true;
}

static ll nextInt() {
    while (inPos < inLen) {
        char c = inBuf[inPos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') inPos++;
        else break;
    }
    bool neg = false;
    if (inPos < inLen && inBuf[inPos] == '-') { neg = true; inPos++; }
    ll v = 0;
    while (inPos < inLen) {
        char c = inBuf[inPos];
        if (c < '0' || c > '9') break;
        v = v * 10 + (c - '0');
        inPos++;
    }
    return neg ? -v : v;
}

/* KD-tree build: split alternately by x / y, median via nth_element */
static int build(int lo, int hi, int dep) {
    if (lo > hi) return 0;
    int mid = (lo + hi) >> 1;
    if (dep & 1) {
        nth_element(P + lo, P + mid, P + hi + 1,
                    [](const Pt &a, const Pt &b) { return a.y < b.y; });
    } else {
        nth_element(P + lo, P + mid, P + hi + 1,
                    [](const Pt &a, const Pt &b) { return a.x < b.x; });
    }
    int u = ++tot;
    nd[u].x = P[mid].x;
    nd[u].y = P[mid].y;
    nd[u].h = P[mid].h;
    nd[u].sum = P[mid].h;
    nd[u].minx = nd[u].maxx = nd[u].x;
    nd[u].miny = nd[u].maxy = nd[u].y;
    nd[u].l = build(lo, mid - 1, dep + 1);
    nd[u].r = build(mid + 1, hi, dep + 1);
    int l = nd[u].l, r = nd[u].r;
    if (l) {
        nd[u].sum += nd[l].sum;
        if (nd[l].minx < nd[u].minx) nd[u].minx = nd[l].minx;
        if (nd[l].maxx > nd[u].maxx) nd[u].maxx = nd[l].maxx;
        if (nd[l].miny < nd[u].miny) nd[u].miny = nd[l].miny;
        if (nd[l].maxy > nd[u].maxy) nd[u].maxy = nd[l].maxy;
    }
    if (r) {
        nd[u].sum += nd[r].sum;
        if (nd[r].minx < nd[u].minx) nd[u].minx = nd[r].minx;
        if (nd[r].maxx > nd[u].maxx) nd[u].maxx = nd[r].maxx;
        if (nd[r].miny < nd[u].miny) nd[u].miny = nd[r].miny;
        if (nd[r].maxy > nd[u].maxy) nd[u].maxy = nd[r].maxy;
    }
    return u;
}

static int stk[MAXN];

/* sum of h over points with a*x + b*y < c */
static ll query(ll a, ll b, ll c, int root) {
    if (!root) return 0;
    ll res = 0;
    int sp = 0;
    stk[sp++] = root;
    while (sp) {
        int u = stk[--sp];
        /* extreme values of a*x+b*y on the bounding box: pick the corner
           that minimises / maximises each coordinate term according to sign */
        ll xlo = (a >= 0) ? nd[u].minx : nd[u].maxx;
        ll xhi = (a >= 0) ? nd[u].maxx : nd[u].minx;
        ll ylo = (b >= 0) ? nd[u].miny : nd[u].maxy;
        ll yhi = (b >= 0) ? nd[u].maxy : nd[u].miny;
        ll fmin = a * xlo + b * ylo;
        ll fmax = a * xhi + b * yhi;
        if (fmax < c) { res += nd[u].sum; continue; }
        if (fmin >= c) continue;
        if (a * nd[u].x + b * nd[u].y < c) res += nd[u].h;
        if (nd[u].l) stk[sp++] = nd[u].l;
        if (nd[u].r) stk[sp++] = nd[u].r;
    }
    return res;
}

int main() {
    if (!readAll(stdin)) return 0;
    int n = (int)nextInt();
    int q = (int)nextInt();
    for (int i = 0; i < n; i++) {
        P[i].x = nextInt();
        P[i].y = nextInt();
        P[i].h = nextInt();
    }
    int root = build(0, n - 1, 0);
    for (int i = 0; i < q; i++) {
        ll a = nextInt();
        ll b = nextInt();
        ll c = nextInt();
        printf("%lld\n", query(a, b, c, root));
    }
    return 0;
}
