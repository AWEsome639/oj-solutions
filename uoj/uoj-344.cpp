// UOJ #344 【清华集训2017】我的生命已如风中残烛
//
// 模型（先写模型再写码）：
//   绳子是折线 s -> P1 -> P2 -> ... -> F，每段直且绷紧；当前圆心 c、剩余长度 r、来向
//   d = unit(c - 前一圆心)。自由端绕 c 顺时针扫，扫到的第一个可及钉子（|cP| < r）成为新圆心；
//   判据是「从 d 顺时针转过的角最小」；同角（多点共线同向）取【最远】者——更远者若也可及，
//   上一段就该挂在它身上了，故 rope 在 P 之后必无钉子，过程无退化。
//   半径每次减 |cP| >= 1（整数坐标、钉子互异），L <= 1e9 ⇒ 答案可达 1e9，必须跳循环：
//   状态只有 (prev,cur) 共 n(n-1) 个，状态重复即整周期跳（每周期半径减 dlt）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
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

/* 顺时针序（与逆时针互为反序），同角仍"远者在前" */
static int cmpAngCW(int c, int a, int b) {
    ll ax = (ll)px_[a] - px_[c], ay = (ll)py_[a] - py_[c];
    ll bx = (ll)px_[b] - px_[c], by = (ll)py_[b] - py_[c];
    int ha = halfOf(ax, ay), hb = halfOf(bx, by);
    ll cr = ax * by - ay * bx;
    ll da = ax * ax + ay * ay, db = bx * bx + by * by;
    bool eq = (cr == 0 && (ax * bx + ay * by) > 0);
    if (eq) { if (da != db) return da > db ? -1 : 1; return 0; }
    /* 非同行：a 在 b 前（顺时针）= b 在 a 前（逆时针） */
    if (ha != hb) return ha > hb ? -1 : 1;   /* 逆时针序先排 half=0，顺时针先排 half=1 */
    return cr < 0 ? -1 : 1;                   /* 同一半平面内 ccw 用 cr>0，顺时针对调 */
}

static int cmpAngGlobal(int c, int a, int b) {
    ll ax = (ll)px_[a] - px_[c], ay = (ll)py_[a] - py_[c];
    ll bx = (ll)px_[b] - px_[c], by = (ll)py_[b] - py_[c];
    int ha = halfOf(ax, ay), hb = halfOf(bx, by);
    if (ha != hb) return ha < hb ? -1 : 1;
    ll cr = ax * by - ay * bx;
    if (cr != 0) return cr > 0 ? -1 : 1;
    ll da = ax * ax + ay * ay, db = bx * bx + by * by;
    if (da != db) return da > db ? -1 : 1;      /* 同角：远者在前 */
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

/* 顺时针偏移 phi in [0,2pi)：phi<pi <=> cross(d,e)<0 ；同扇区内 cross(e1,e2)<0 表示 e1 更靠前 */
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
        if (d2 == 0) continue;                 /* 圆心自身 */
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
            std::sort(ordIdx[c], ordIdx[c] + sz, cmp);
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
                    /* 顺时针序中"e 在 d 之前" == angLess(d, e) */
                    if (angLess(dx, dy, ex, ey)) lo = mid + 1; else hi = mid;
                }
                startPos[c][p] = (lo == sz) ? 0 : lo;
            }
        }
        if (visIt == NULL) {                  /* 按全局最大 n 一次性分配 */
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
            ld R = (ld)L, C = 0;                     /* Kahan: R + C */
            ld rr = (R + C) * (R + C);
            long long cnt = 1;
            int cur = queryLinear(sx, sy, dx0, dy0, rr);
            if (cur < 0) { printf("%lld\n", cnt); stamp++; continue; }
            {   /* 第一段：s -> cur */
                ll ex = (ll)px_[cur] - sx, ey = (ll)py_[cur] - sy;
                ld dist = sqrtl((ld)(ex * ex + ey * ey));
                ld y = -dist - C, t2 = R + y; C = (t2 - R) - y; R = t2;
                cnt++;
            }
            ld rr2 = (R + C) * (R + C);
            int nxt = queryLinear(px_[cur], py_[cur], (ll)px_[cur] - sx, (ll)py_[cur] - sy, rr2);
            if (nxt < 0) { printf("%lld\n", cnt); stamp++; continue; }
            int p = cur;
            {   /* 第二段：cur -> nxt */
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
                if (it > 4 * n * n + 1024) break;   /* 理论上界保护 */
            }
            printf("%lld\n", cnt);
            stamp++;
        }
    }
    return 0;
}
