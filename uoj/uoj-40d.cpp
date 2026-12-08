// UOJ 40 【清华集训2014】卡常数 —— 第 2 次：常数重写
// 模型（与 40c 同，语义未改）：
//   f(x)=a*x-b*sin(x), f'=a-b*cos(x) >= a-b > 0  => 严格增，可逆
//   decode(enc) = (f^{-1}(enc) - 1) / last_res；event 参数加密，type 明文
//   查询：求唯一 p 使 |p-c|^2 == r^2  ->  最小化 | |p-c|^2 - r^2 |，kd-tree 盒剪枝
// 本轮只改常数与搜索方式：
//   1) finv 收敛判据从 1e-22 改成「用到 double 精度为止」+ 迭代上限 8（旧版在 arm64/ld=double
//      上永远达不到 1e-22，白跑满 100 次 sinl/cosl —— 实测解码占总时长 37%）
//   2) 每个节点只算一次盒下界（旧版父算子、子进栈又算一遍 = 2 倍）
//   3) 迭代栈替代递归，先近后远的显式顺序
//   4) 找到 gap <= 1e-9 的解立即整体退出（题面保证球面点唯一；阈值远大于 double 噪声
//      ~3e-10，又远小于次优 gap）
//   5) 热循环全部 double（x86 上避开 80-bit x87），点表/节点表连续、节点 64B 对齐
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <algorithm>

#ifndef EARLY_TOL
#define EARLY_TOL 1e-9
#endif
#ifndef REBUILD_DIV
#define REBUILD_DIV 8
#endif
static const int MAXN = 100005;

static int N, M;
static double A, B;

// ---------------- fast input ----------------
static char *fbuf;
static long fpos, flen;

static void readAll() {
    FILE *fp = stdin;
    size_t cap = 1 << 20, len = 0;
    fbuf = (char *)malloc(cap + 64);
    if (!fbuf) { fprintf(stderr, "oom\n"); exit(1); }
    for (;;) {
        if (len == cap) { cap <<= 1; fbuf = (char *)realloc(fbuf, cap + 64); }
        size_t n = fread(fbuf + len, 1, cap - len, fp);
        if (n == 0) break;
        len += n;
    }
    fbuf[len] = 0;
    flen = (long)len;
    fpos = 0;
}

static inline void skipws() {
    while (fpos < flen) {
        char c = fbuf[fpos];
        if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.') break;
        ++fpos;
    }
}

static inline double readNum() {
    skipws();
    int sgn = 1;
    if (fpos < flen && (fbuf[fpos] == '-' || fbuf[fpos] == '+')) {
        if (fbuf[fpos] == '-') sgn = -1;
        ++fpos;
    }
    double v = 0;
    while (fpos < flen) {
        char c = fbuf[fpos];
        if (c < '0' || c > '9') break;
        v = v * 10.0 + (double)(c - '0');
        ++fpos;
    }
    if (fpos < flen && fbuf[fpos] == '.') {
        ++fpos;
        double f = 0.1;
        while (fpos < flen) {
            char c = fbuf[fpos];
            if (c < '0' || c > '9') break;
            v += (double)(c - '0') * f;
            f *= 0.1;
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
// f(y)=A*y-B*sin(y) 严格增；|a*y-e|<=b 给出紧括号 [ (e-b)/a, (e+b)/a ]（宽 2b/a）。
static inline double finv(double e) {
    double lo = (e - B) / A, hi = (e + B) / A;
    double y = e / A;
    if (!(y > lo && y < hi)) y = (lo + hi) * 0.5;
    for (int it = 0; it < 100; ++it) {
        double s = sin(y), c = cos(y);
        double fy = A * y - B * s;
        double d = A - B * c;                 // >= A-B > 0
        if (fy < e) lo = y; else hi = y;
        double ny = y - (fy - e) / d;
        if (!(ny > lo && ny < hi)) ny = (lo + hi) * 0.5;
        if (ny == y) { y = ny; break; }       // 不动点 = 双精度可表示的最优解
        y = ny;
    }
    return y;
}

// ---------------- points ----------------
static double PX[MAXN], PY[MAXN], PZ[MAXN];

// ---------------- KD-tree ----------------
struct KdNode {
    double x0, y0, z0, x1, y1, z1;
    int l, r, id;
};
static KdNode nd[MAXN];
static int pos0[MAXN];
static int par[MAXN];
static int gDim;

static inline double coordOf(int id, int d) {
    return d == 0 ? PX[id] : (d == 1 ? PY[id] : PZ[id]);
}
static bool cmpId(int a, int b) { return coordOf(a, gDim) < coordOf(b, gDim); }

static inline void pull(int o) {
    int id = nd[o].id;
    double x0 = PX[id], x1 = x0, y0 = PY[id], y1 = y0, z0 = PZ[id], z1 = z0;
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

// ---------------- query ----------------
static double qx, qy, qz, qr2, bestSq;
static int bestId;

static inline double boxDiff(int o) {
    // 无分支版：每个轴
    //   dmin = max(x0-qx, qx-x1, 0),  dmax = max(|qx-x0|,|qx-x1|)
    // 返回值 = max(mn - r2, r2 - mx)：>0 才是「盒整体离球壳的距离」，<=0 表示球壳穿过盒（不剪）
    const KdNode &n = nd[o];
    double x0 = qx - n.x0, x1 = qx - n.x1;
    double y0 = qy - n.y0, y1 = qy - n.y1;
    double z0 = qz - n.z0, z1 = qz - n.z1;
    double m0 = fmax(-x0, x1), m1 = fmax(-y0, y1), m2 = fmax(-z0, z1);
    if (m0 < 0) m0 = 0;
    if (m1 < 0) m1 = 0;
    if (m2 < 0) m2 = 0;
    double mn = m0 * m0 + m1 * m1 + m2 * m2;
    double mx = fmax(x0 * x0, x1 * x1) + fmax(y0 * y0, y1 * y1) + fmax(z0 * z0, z1 * z1);
    return fmax(mn - qr2, qr2 - mx);
}

// 迭代 DFS：栈里放 (节点, 已算好的盒下界)，每个节点只算一次 boxDiff
static int stN[160];
static double stG[160];

static void query() {
    bestSq = 1e100;
    bestId = 0;
    double g = boxDiff(1);
    if (g >= bestSq) return;
    int sp = 0;
    stN[0] = 1; stG[0] = g; sp = 1;
    while (sp) {
        --sp;
        int o = stN[sp];
        if (stG[sp] >= bestSq) continue;
        int id = nd[o].id;
        double dx = PX[id] - qx, dy = PY[id] - qy, dz = PZ[id] - qz;
        double s = dx * dx + dy * dy + dz * dz - qr2;
        if (s < 0) s = -s;
        if (s < bestSq) {
            bestSq = s; bestId = id;
            if (s <= EARLY_TOL) return;
        }
        int a = nd[o].l, b = nd[o].r;
        if (a && b) {
            double ga = boxDiff(a), gb = boxDiff(b);
            if (ga < gb) {
                if (gb < bestSq) { stN[sp] = b; stG[sp] = gb; ++sp; }
                if (ga < bestSq) { stN[sp] = a; stG[sp] = ga; ++sp; }
            } else {
                if (ga < bestSq) { stN[sp] = a; stG[sp] = ga; ++sp; }
                if (gb < bestSq) { stN[sp] = b; stG[sp] = gb; ++sp; }
            }
        } else if (a) {
            double ga = boxDiff(a);
            if (ga < bestSq) { stN[sp] = a; stG[sp] = ga; ++sp; }
        } else if (b) {
            double gb = boxDiff(b);
            if (gb < bestSq) { stN[sp] = b; stG[sp] = gb; ++sp; }
        }
    }
}

// ---------------- main ----------------
int main() {
    readAll();
    N = readInt();
    M = readInt();
    A = readNum();
    B = readNum();
    if (N > MAXN - 4 || N <= 0) { fprintf(stderr, "bad N %d\n", N); exit(1); }
    if (M < 0) { fprintf(stderr, "bad M %d\n", M); exit(1); }

    for (int i = 1; i <= N; ++i) {
        PX[i] = readNum();
        PY[i] = readNum();
        PZ[i] = readNum();
    }

    int *ids = tmpIds;
    for (int i = 1; i <= N; ++i) ids[i - 1] = i;
    build(1, 0, ids, 0, N - 1, 0);

    double lastRes = 0.1;
    char obuf[1 << 16];
    int olen = 0;

    int dirty = 0;
    int rebuildAfter = N / REBUILD_DIV + 16;

    for (int ev = 0; ev < M; ++ev) {
        int t = readInt();
        if (t == 0) {
            double ei = readNum();
            double ex = readNum(), ey = readNum(), ez = readNum();
            int i = (int)llround((finv(ei) - 1.0) / lastRes);
            if (i < 1 || i > N) { fprintf(stderr, "bad index %d at event %d\n", i, ev); exit(1); }
            PX[i] = (finv(ex) - 1.0) / lastRes;
            PY[i] = (finv(ey) - 1.0) / lastRes;
            PZ[i] = (finv(ez) - 1.0) / lastRes;
            int o = pos0[i];
            while (o) { pull(o); o = par[o]; }
            if (++dirty >= rebuildAfter) { rebuildAll(); dirty = 0; }
        } else if (t == 1) {
            qx = (finv(readNum()) - 1.0) / lastRes;
            qy = (finv(readNum()) - 1.0) / lastRes;
            qz = (finv(readNum()) - 1.0) / lastRes;
            double r = (finv(readNum()) - 1.0) / lastRes;
            qr2 = r * r;
            query();
            if (bestId < 1 || bestId > N) { fprintf(stderr, "no answer at event %d\n", ev); exit(1); }
            lastRes = (double)bestId;
            if (olen + 8 > (1 << 16)) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
            if (bestId >= 10000) obuf[olen++] = (char)('0' + bestId / 10000 % 10);
            if (bestId >= 1000) obuf[olen++] = (char)('0' + bestId / 1000 % 10);
            if (bestId >= 100) obuf[olen++] = (char)('0' + bestId / 100 % 10);
            if (bestId >= 10) obuf[olen++] = (char)('0' + bestId / 10 % 10);
            obuf[olen++] = (char)('0' + bestId % 10);
            obuf[olen++] = '\n';
        } else {
            fprintf(stderr, "bad event type %d at %d\n", t, ev);
            exit(1);
        }
    }
    if (olen) fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
