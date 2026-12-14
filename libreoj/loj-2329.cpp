#include <bits/stdc++.h>
// LOJ 2329 / P4227 [Tsinghua Camp 2017] My life is like a dying candle.
//
// Model: the rope is a taut polyline s -> P1 -> ... -> F.  The current center
// is c, the remaining free-rope length is r, and the incoming direction is
// d = unit(c - previous center).  The free endpoint circles c clockwise; the
// first reachable nail (|cP| < r) encountered in clockwise angular order
// becomes the new center.  For nails sharing the same ray the farther one
// wins (otherwise the rope would already have hung on it at the previous
// segment).
//
// Each wrap shortens the radius by |cP| >= 1, and L <= 1e9, so the answer
// can reach 1e9: we must skip whole cycles.  The only state is (prev, cur),
// n*(n-1) possibilities; repeating a state means a periodic cycle, and we
// divide the remaining length by the cycle radius drop.
using namespace std;
typedef long long ll;
typedef long double ld;

static const int MAXN = 505;
static int n, m;
static int px_[MAXN], py_[MAXN];

static inline ll d2p(int a, int b) {
    ll dx = (ll)px_[a] - px_[b], dy = (ll)py_[a] - py_[b];
    return dx * dx + dy * dy;
}

static int ordCnt[MAXN];
static int ordIdx[MAXN][MAXN];
static int ordD2[MAXN][MAXN];
static int blkMin[MAXN][16];
static int startPos[MAXN][MAXN];

static inline int halfOf(ll x, ll y) { return (y > 0 || (y == 0 && x > 0)) ? 0 : 1; }

static inline bool angLess(ll ex, ll ey, ll dx, ll dy) {
    int he = halfOf(ex, ey), hd = halfOf(dx, dy);
    if (he != hd) return he < hd;
    return (ex * dy - ey * dx) > 0;
}

/* clockwise order; on the same ray the farther point comes first */
static int cmpAngCW(int c, int a, int b) {
    ll ax = (ll)px_[a] - px_[c], ay = (ll)py_[a] - py_[c];
    ll bx = (ll)px_[b] - px_[c], by = (ll)py_[b] - py_[c];
    int ha = halfOf(ax, ay), hb = halfOf(bx, by);
    ll cr = ax * by - ay * bx;
    ll da = ax * ax + ay * ay, db = bx * bx + by * by;
    bool eq = (cr == 0 && (ax * bx + ay * by) > 0);
    if (eq) { if (da != db) return da > db ? -1 : 1; return 0; }
    if (ha != hb) return ha > hb ? -1 : 1;
    return cr < 0 ? -1 : 1;
}

static int cmpAngGlobal(int c, int a, int b) {
    ll ax = (ll)px_[a] - px_[c], ay = (ll)py_[a] - py_[c];
    ll bx = (ll)px_[b] - px_[c], by = (ll)py_[b] - py_[c];
    int ha = halfOf(ax, ay), hb = halfOf(bx, by);
    if (ha != hb) return ha < hb ? -1 : 1;
    ll cr = ax * by - ay * bx;
    if (cr != 0) return cr > 0 ? -1 : 1;
    ll da = ax * ax + ay * ay, db = bx * bx + by * by;
    if (da != db) return da > db ? -1 : 1;
    return 0;
}

struct AngCmp {
    int c;
    bool clockwise;
    bool operator()(int a, int b) const {
        return clockwise ? (cmpAngCW(c, a, b) < 0) : (cmpAngGlobal(c, a, b) < 0);
    }
};

static int *visIt, *visStamp; static ld *visR; static int stamp = 1;
static vector<ld> rhoBuf;

static inline int findFrom(int c, int st, ld rr) {
    int sz = ordCnt[c], k = st, lim = sz;
    const int *d2 = ordD2[c];
    const int *bm = blkMin[c];
    while (k < lim) {
        if ((ld)d2[k] < rr) return k;
        if ((k & 31) == 0 && (ld)bm[k >> 5] >= rr) k += 32; else ++k;
    }
    k = 0; lim = st;
    while (k < lim) {
        if ((ld)d2[k] < rr) return k;
        if ((k & 31) == 0 && (ld)bm[k >> 5] >= rr) k += 32; else ++k;
    }
    return -1;
}

/* relative clockwise sector of e against d: 0 = within the clockwise half */
static inline int sectorCW(ll dx, ll dy, ll ex, ll ey) {
    ll cr = dx * ey - dy * ex, dt = dx * ex + dy * ey;
    return (cr < 0 || (cr == 0 && dt > 0)) ? 0 : 1;
}
static inline int cmpRel(ll dx, ll dy, ll e1x, ll e1y, ll e2x, ll e2y) {
    int s1 = sectorCW(dx, dy, e1x, e1y), s2 = sectorCW(dx, dy, e2x, e2y);
    if (s1 != s2) return s1 < s2 ? -1 : 1;
    ll cr = e1x * e2y - e1y * e2x;
    if (cr < 0) return -1;
    if (cr > 0) return 1;
    return 0;
}

static int queryLinear(int cx, int cy, ll dx, ll dy, ld rr) {
    int best = -1; ll bestD2 = -1;
    for (int p = 0; p < n; p++) {
        ll ex = (ll)px_[p] - cx, ey = (ll)py_[p] - cy;
        ll d2 = ex * ex + ey * ey;
        if (d2 == 0) continue;
        if ((ld)d2 >= rr) continue;
        if (best < 0) { best = p; bestD2 = d2; continue; }
        ll fx = (ll)px_[best] - cx, fy = (ll)py_[best] - cy;
        int cf = cmpRel(dx, dy, fx, fy, ex, ey);
        if (cf > 0) { best = p; bestD2 = d2; }
        else if (cf == 0 && d2 > bestD2) { best = p; bestD2 = d2; }
    }
    return best;
}

int main(void) {
    static char outbuf[1 << 23];
    setvbuf(stdout, outbuf, _IOFBF, sizeof(outbuf));
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 0; tc < T; tc++) {
        if (scanf("%d %d", &n, &m) != 2) return 0;
        for (int i = 0; i < n; i++) scanf("%d %d", &px_[i], &py_[i]);
        for (int c = 0; c < n; c++) {
            int sz = 0;
            for (int p = 0; p < n; p++) if (p != c) ordIdx[c][sz++] = p;
            AngCmp cmp; cmp.c = c;
            cmp.clockwise = true;
            sort(ordIdx[c], ordIdx[c] + sz, cmp);
            ordCnt[c] = sz;
            int *arr = ordIdx[c];
            for (int k = 0; k < sz; k++) {
                int p = arr[k];
                ordD2[c][k] = (int)d2p(c, p);
            }
            int nb = (sz + 31) / 32;
            for (int b = 0; b < nb; b++) blkMin[c][b] = 0x7fffffff;
            for (int k = 0; k < sz; k++) {
                int b = k >> 5;
                if (ordD2[c][k] < blkMin[c][b]) blkMin[c][b] = ordD2[c][k];
            }
            for (int p = 0; p < n; p++) {
                if (p == c) { startPos[c][p] = 0; continue; }
                ll dx = (ll)px_[c] - px_[p], dy = (ll)py_[c] - py_[p];
                int lo = 0, hi = sz;
                while (lo < hi) {
                    int mid = (lo + hi) >> 1;
                    int q = arr[mid];
                    ll ex = (ll)px_[q] - px_[c], ey = (ll)py_[q] - py_[c];
                    if (angLess(dx, dy, ex, ey)) lo = mid + 1; else hi = mid;
                }
                startPos[c][p] = (lo == sz) ? 0 : lo;
            }
        }
        if (visIt == NULL) {
            size_t cap = (size_t)MAXN * MAXN;
            visIt = (int *)malloc(sizeof(int) * cap);
            visStamp = (int *)calloc(cap, sizeof(int));
            visR = (ld *)malloc(sizeof(ld) * cap);
        }
        for (int qi = 0; qi < m; qi++) {
            if (stamp > 2000000000) { memset(visStamp, 0, sizeof(int) * (size_t)MAXN * MAXN); stamp = 1; }
            int sx, sy, tx, ty; ll L;
            scanf("%d %d %d %d %lld", &sx, &sy, &tx, &ty, &L);
            ll dx0 = (ll)tx - sx, dy0 = (ll)ty - sy;
            if (dx0 == 0 && dy0 == 0) dx0 = 1;
            ld R = (ld)L, C = 0;                     /* Kahan compensated R+C */
            ld rr = (R + C) * (R + C);
            long long cnt = 1;
            int cur = queryLinear(sx, sy, dx0, dy0, rr);
            if (cur < 0) { printf("%lld\n", cnt); stamp++; continue; }
            {   /* first segment: s -> cur */
                ll ex = (ll)px_[cur] - sx, ey = (ll)py_[cur] - sy;
                ld dist = sqrtl((ld)(ex * ex + ey * ey));
                ld y = -dist - C, t2 = R + y; C = (t2 - R) - y; R = t2;
                cnt++;
            }
            ld rr2 = (R + C) * (R + C);
            int nxt = queryLinear(px_[cur], py_[cur], (ll)px_[cur] - sx, (ll)py_[cur] - sy, rr2);
            if (nxt < 0) { printf("%lld\n", cnt); stamp++; continue; }
            int p = cur;
            {   /* second segment: cur -> nxt */
                ll ex = (ll)px_[nxt] - px_[p], ey = (ll)py_[nxt] - py_[p];
                ld dist = sqrtl((ld)(ex * ex + ey * ey));
                ld y = -dist - C, t2 = R + y; C = (t2 - R) - y; R = t2;
                cnt++;
            }
            int c = nxt;
            int it = 0;
            rhoBuf.clear();
            for (;;) {
                int key = c * n + p;
                if (visStamp[key] == stamp) {
                    ld r0 = visR[key];
                    ld dlt = r0 - (R + C);
                    if (dlt > 0) {
                        int t0 = visIt[key];
                        ld Rmax = 0;
                        for (int i = t0; i < it; i++) if (rhoBuf[i] > Rmax) Rmax = rhoBuf[i];
                        if ((R + C) > Rmax) {
                            ld kf = floorl(((R + C) - Rmax) / dlt);
                            if (kf > 0) {
                                long long k = (long long)kf;
                                cnt += k * (long long)(it - t0);
                                ld dec = (ld)k * dlt;
                                ld y = -dec - C, t2 = R + y; C = (t2 - R) - y; R = t2;
                            }
                        }
                    }
                }
                visStamp[key] = stamp; visIt[key] = it; visR[key] = R + C;
                ld rr3 = (R + C) * (R + C);
                int st = startPos[c][p];
                int kk = -1;
                if ((ld)ordD2[c][st] < rr3) kk = st;
                else kk = findFrom(c, st, rr3);
                if (kk < 0) break;
                int np = ordIdx[c][kk];
                ll ex = (ll)px_[np] - px_[c], ey = (ll)py_[np] - py_[c];
                ld dist = sqrtl((ld)(ex * ex + ey * ey));
                rhoBuf.push_back(dist);
                it++;
                ld y = -dist - C, t2 = R + y; C = (t2 - R) - y; R = t2;
                cnt++;
                p = c; c = np;
                if (it > 4 * n * n + 1024) break;
            }
            printf("%lld\n", cnt);
            stamp++;
        }
    }
    return 0;
}
