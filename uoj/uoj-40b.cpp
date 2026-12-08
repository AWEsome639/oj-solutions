// UOJ 40 【清华集训2014】卡常数
// model:
//   f(x)=a*x-b*sin(x), f'=a-b*cos(x) >= a-b > 0  => strictly increasing
//   inverting: a*y = e + b*sin(y)  =>  y in [(e-b)/a,(e+b)/a]  (tight bracket)
//   decode(enc) = (f^{-1}(enc) - 1) / last_res
//   event params (i,x,y,z,r) are encrypted; type 0/1 is plain.
//   query: unique point with dist(cam, center) == r  -> min |d^2-r^2| via KD-tree,
//   prune box iff min_{p in box} | |p-c|^2 - r^2 | >= best   (all in squared units)
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <algorithm>

typedef long double ld;

#ifndef REBUILD_DIV
#define REBUILD_DIV 8
#endif
static const int MAXN = 70000;

static int N, M;
static ld A, B;

// ---------------- fast input ----------------
static char *fbuf;
static long fpos, flen;

static void readAll(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) fp = stdin;                  /* /dev/stdin 在判题机上可能不可开，退回 stdin */
    size_t cap = 1 << 20, len = 0;
    fbuf = (char *)malloc(cap);
    if (!fbuf) { fprintf(stderr, "oom\n"); exit(1); }
    for (;;) {
        if (len == cap) { cap <<= 1; fbuf = (char *)realloc(fbuf, cap); }
        size_t n = fread(fbuf + len, 1, cap - len, fp);
        if (n == 0) break;
        len += n;
    }
    fbuf[len] = 0;
    if (fp != stdin) fclose(fp);
    flen = (long)len;
    fpos = 0;
}

static inline void skipws() {
    while (fpos < flen) {
        char c = fbuf[fpos];
        if ((c >= '0' && c <= '9') || c == '-' || c == '+') break;
        ++fpos;
    }
}

static inline ld readLD() {
    skipws();
    int sgn = 1;
    if (fpos < flen && (fbuf[fpos] == '-' || fbuf[fpos] == '+')) {
        if (fbuf[fpos] == '-') sgn = -1;
        ++fpos;
    }
    ld v = 0;
    while (fpos < flen) {
        char c = fbuf[fpos];
        if (c < '0' || c > '9') break;
        v = v * 10.0L + (ld)(c - '0');
        ++fpos;
    }
    if (fpos < flen && fbuf[fpos] == '.') {
        ++fpos;
        ld f = 0.1L;
        while (fpos < flen) {
            char c = fbuf[fpos];
            if (c < '0' || c > '9') break;
            v += (ld)(c - '0') * f;
            f *= 0.1L;
            ++fpos;
        }
    }
    return sgn * v;
}

static inline int readInt() {
    skipws();
    int sgn = 1;
    if (fpos < flen && (fbuf[fpos] == '-' || fbuf[fpos] == '+')) {
        if (fbuf[fpos] == '-') sgn = -1;
        ++fpos;
    }
    int v = 0;
    while (fpos < flen) {
        char c = fbuf[fpos];
        if (c < '0' || c > '9') break;
        v = v * 10 + (c - '0');
        ++fpos;
    }
    return sgn * v;
}

// ---------------- inverse of f ----------------
// f(y) = A*y - B*sin(y) is strictly increasing (A>B>=0).
static inline ld finvRoot(ld e) {
    ld lo = (e - B) / A, hi = (e + B) / A;   // f(lo)<=e<=f(hi)
    ld y = e / A;
    if (!(y > lo && y < hi)) y = (lo + hi) * 0.5L;
    for (int it = 0; it < 100; ++it) {
        ld sy = sinl(y), cy = cosl(y);
        ld fy = A * y - B * sy;
        ld d = A - B * cy;                    // >= A-B > 0
        if (fy < e) lo = y; else hi = y;
        ld ny = y - (fy - e) / d;
        if (!(ny > lo && ny < hi)) ny = (lo + hi) * 0.5L;
        if (hi - lo <= 1e-22L * (1.0L + fabsl(y))) return ny;
        y = ny;
    }
    return y;
}

// ---------------- points ----------------
static ld PX[MAXN], PY[MAXN], PZ[MAXN];

// ---------------- KD-tree ----------------
struct KdNode {
    int l, r, id, dim;
    ld x0, y0, z0, x1, y1, z1;
};
static KdNode nd[MAXN];
static int pos0[MAXN];   // point id -> node index
static int par[MAXN];
static int gDim;

static inline ld coordOf(int id, int d) {
    return d == 0 ? PX[id] : (d == 1 ? PY[id] : PZ[id]);
}
static bool cmpId(int a, int b) { return coordOf(a, gDim) < coordOf(b, gDim); }

static inline void pull(int o) {
    int id = nd[o].id;
    ld x0 = PX[id], x1 = x0, y0 = PY[id], y1 = y0, z0 = PZ[id], z1 = z0;
    int a = nd[o].l, b = nd[o].r;
    if (a) {
        if (nd[a].x0 < x0) x0 = nd[a].x0;
        if (nd[a].x1 > x1) x1 = nd[a].x1;
        if (nd[a].y0 < y0) y0 = nd[a].y0;
        if (nd[a].y1 > y1) y1 = nd[a].y1;
        if (nd[a].z0 < z0) z0 = nd[a].z0;
        if (nd[a].z1 > z1) z1 = nd[a].z1;
    }
    if (b) {
        if (nd[b].x0 < x0) x0 = nd[b].x0;
        if (nd[b].x1 > x1) x1 = nd[b].x1;
        if (nd[b].y0 < y0) y0 = nd[b].y0;
        if (nd[b].y1 > y1) y1 = nd[b].y1;
        if (nd[b].z0 < z0) z0 = nd[b].z0;
        if (nd[b].z1 > z1) z1 = nd[b].z1;
    }
    nd[o].x0 = x0; nd[o].x1 = x1;
    nd[o].y0 = y0; nd[o].y1 = y1;
    nd[o].z0 = z0; nd[o].z1 = z1;
}

static void build(int o, int p, int *ids, int l, int r, int d) {
    int mid = (l + r) >> 1;
    gDim = d;
    std::nth_element(ids + l, ids + mid, ids + r + 1, cmpId);
    int id = ids[mid];
    nd[o].id = id;
    nd[o].dim = d;
    nd[o].l = nd[o].r = 0;
    par[o] = p;
    pos0[id] = o;
    int szL = mid - l;
    if (mid > l) {
        nd[o].l = o + 1;
        build(o + 1, o, ids, l, mid - 1, d == 2 ? 0 : d + 1);
    }
    if (mid < r) {
        int rc = o + 1 + szL;
        nd[o].r = rc;
        build(rc, o, ids, mid + 1, r, d == 2 ? 0 : d + 1);
    }
    pull(o);
}

static int tmpIds[MAXN];
static int collectCnt;
static void collect(int o) {
    if (!o) return;
    collect(nd[o].l);
    tmpIds[collectCnt++] = nd[o].id;
    collect(nd[o].r);
}

static void rebuildAll() {
    collectCnt = 0;
    collect(1);
    build(1, 0, tmpIds, 0, N - 1, 0);
}

// query state
static ld qx, qy, qz, qr2, bestSq;
static int bestId;

static inline void evalPt(int id) {
    ld dx = PX[id] - qx, dy = PY[id] - qy, dz = PZ[id] - qz;
    ld s = dx * dx + dy * dy + dz * dz;
    ld df = s - qr2;
    if (df < 0) df = -df;
    if (df < bestSq) { bestSq = df; bestId = id; }
}

static inline ld boxDiff(int o) {
    ld mn = 0, mx = 0, t, m;
    if (qx < nd[o].x0) { t = nd[o].x0 - qx; mn += t * t; }
    else if (qx > nd[o].x1) { t = qx - nd[o].x1; mn += t * t; }
    t = qx - nd[o].x0; m = t * t;
    t = qx - nd[o].x1; t *= t; if (t > m) m = t;
    mx += m;

    if (qy < nd[o].y0) { t = nd[o].y0 - qy; mn += t * t; }
    else if (qy > nd[o].y1) { t = qy - nd[o].y1; mn += t * t; }
    t = qy - nd[o].y0; m = t * t;
    t = qy - nd[o].y1; t *= t; if (t > m) m = t;
    mx += m;

    if (qz < nd[o].z0) { t = nd[o].z0 - qz; mn += t * t; }
    else if (qz > nd[o].z1) { t = qz - nd[o].z1; mn += t * t; }
    t = qz - nd[o].z0; m = t * t;
    t = qz - nd[o].z1; t *= t; if (t > m) m = t;
    mx += m;

    if (mn > qr2) return mn - qr2;
    if (mx < qr2) return qr2 - mx;
    return 0;
}

static void search(int o) {
    if (!o) return;
    if (boxDiff(o) >= bestSq) return;
    evalPt(nd[o].id);
    int a = nd[o].l, b = nd[o].r;
    if (a && b) {
        ld da = boxDiff(a), db = boxDiff(b);
        if (da <= db) {
            if (da < bestSq) search(a);
            if (db < bestSq) search(b);
        } else {
            if (db < bestSq) search(b);
            if (da < bestSq) search(a);
        }
    } else if (a) {
        search(a);
    } else if (b) {
        search(b);
    }
}

// ---------------- main ----------------
int main(int argc, char **argv) {
    readAll("/dev/stdin");
    N = readInt();
    M = readInt();
    A = readLD();
    B = readLD();
    if (N > MAXN - 4 || N <= 0) { fprintf(stderr, "bad N %d\n", N); exit(1); }

    for (int i = 1; i <= N; ++i) {
        PX[i] = readLD();
        PY[i] = readLD();
        PZ[i] = readLD();
    }

    int *ids = tmpIds;
    for (int i = 1; i <= N; ++i) ids[i - 1] = i;
    build(1, 0, ids, 0, N - 1, 0);

    ld lastRes = 0.1L;
    char obuf[1 << 16];
    int olen = 0;

    int dirty = 0;
    int rebuildAfter = N / REBUILD_DIV + 16;

    for (int ev = 0; ev < M; ++ev) {
        int t = readInt();
        if (t == 0) {
            ld ei = readLD();
            ld ex = readLD(), ey = readLD(), ez = readLD();
            int i = (int)llroundl((finvRoot(ei) - 1.0L) / lastRes);
            if (i < 1) i = 1;
            if (i > N) i = N;
            PX[i] = (finvRoot(ex) - 1.0L) / lastRes;
            PY[i] = (finvRoot(ey) - 1.0L) / lastRes;
            PZ[i] = (finvRoot(ez) - 1.0L) / lastRes;
            int o = pos0[i];
            while (o) { pull(o); o = par[o]; }
            if (++dirty >= rebuildAfter) { rebuildAll(); dirty = 0; }
        } else {
            qx = (finvRoot(readLD()) - 1.0L) / lastRes;
            qy = (finvRoot(readLD()) - 1.0L) / lastRes;
            qz = (finvRoot(readLD()) - 1.0L) / lastRes;
            ld r = (finvRoot(readLD()) - 1.0L) / lastRes;
            qr2 = r * r;
            bestSq = 1e100L;
            bestId = 0;
            search(1);
            lastRes = (ld)bestId;
            if (olen + 16 > (1 << 16)) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
            if (bestId >= 10000) obuf[olen++] = (char)('0' + bestId / 10000 % 10);
            if (bestId >= 1000) obuf[olen++] = (char)('0' + bestId / 1000 % 10);
            if (bestId >= 100) obuf[olen++] = (char)('0' + bestId / 100 % 10);
            if (bestId >= 10) obuf[olen++] = (char)('0' + bestId / 10 % 10);
            obuf[olen++] = (char)('0' + bestId % 10);
            obuf[olen++] = '\n';
        }
    }
    if (olen) fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
