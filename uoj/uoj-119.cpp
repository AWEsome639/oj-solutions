// UOJ #119 【UR #8】决战圆锥曲线
// 标准 IO（附件仅 ex_conic1/2，无 grader.cpp）=> 自带 main
//
// 题面要点: 点 i 的横坐标恒为 i, 纵坐标 y_i in [0,100000]。
// 操作: C 单点改 y; R 区间 y <- 100000-y; Q a b c 求区间 max(a*i + b*y_i + c*i*y_i)。
//
// 做法: 线段树维护区间 maxY / minY + 翻转懒标记 (R 操作把 [maxY,minY] 映到
//       [100000-minY, 100000-maxY], O(1) 完成)。查询用分支限界:
//       c>=0, a>=0, b>=0 且 i 与 y 都非负 => 对完整覆盖结点 [l,r]
//         F(i)=a*i+(b+c*i)*y_i <= a*r+(b+c*r)*maxY   (两因子均随 i 递增)
//       该上界 <= 当前最优即剪枝, 否则先走"上界大的孩子"再走另一个。
//       p,q 由随机数产生 => 区间随机, 剪枝实测极强。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

typedef long long ll;

static const int MAXN = 100005;
static const int YCAP = 100000;

static int n, m;
static int maxY[MAXN << 2];
static int minY[MAXN << 2];
static unsigned char lz[MAXN << 2]; // 0/1 翻转懒标记

static int initY[MAXN];

static void build(int o, int l, int r) {
    lz[o] = 0;
    if (l == r) {
        maxY[o] = minY[o] = initY[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    maxY[o] = std::max(maxY[o << 1], maxY[o << 1 | 1]);
    minY[o] = std::min(minY[o << 1], minY[o << 1 | 1]);
}

static inline void applyFlip(int o) {
    int nh = YCAP - minY[o];
    int nl = YCAP - maxY[o];
    maxY[o] = nh;
    minY[o] = nl;
    lz[o] ^= 1u;
}

static inline void pushDown(int o) {
    if (lz[o]) {
        applyFlip(o << 1);
        applyFlip(o << 1 | 1);
        lz[o] = 0;
    }
}

static inline void pullUp(int o) {
    maxY[o] = std::max(maxY[o << 1], maxY[o << 1 | 1]);
    minY[o] = std::min(minY[o << 1], minY[o << 1 | 1]);
}

// 单点置值
static void pointSet(int o, int l, int r, int pos, int val) {
    if (l == r) {
        maxY[o] = minY[o] = val;
        lz[o] = 0;
        return;
    }
    pushDown(o);
    int mid = (l + r) >> 1;
    if (pos <= mid) pointSet(o << 1, l, mid, pos, val);
    else pointSet(o << 1 | 1, mid + 1, r, pos, val);
    pullUp(o);
}

// 区间翻转
static void rangeFlip(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        applyFlip(o);
        return;
    }
    pushDown(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeFlip(o << 1, l, mid, ql, qr);
    if (qr > mid) rangeFlip(o << 1 | 1, mid + 1, r, ql, qr);
    pullUp(o);
}

// 结点 [L,R] 对给定 (a,b,c) 的上界: i<=R 且 y<=maxY 时
//   a*i+(b+c*i)*y <= a*R+(b+c*R)*maxY    (a,c,b>=0 => 两因子随 i 递增)
static inline ll ubOf(int o, int L, int R, ll a, ll b, ll c) {
    (void)L;
    return a * (ll)R + (b + c * (ll)R) * (ll)maxY[o];
}

// 查询: 分支限界。注意: 结点带翻转懒标记时其孩子是陈旧的 =>
// 一旦要下探孩子必须先 pushDown。
static void queryMax(int o, int l, int r, int ql, int qr,
                     ll a, ll b, ll c, ll &best) {
    if (ql <= l && r <= qr) {
        ll ub = ubOf(o, l, r, a, b, c);
        if (ub <= best) return;      // 上界不优 => 整段剪掉
        if (l == r) { best = ub; return; } // 叶子上界即真值
    } else if (l == r) {
        return;
    }
    pushDown(o);                     // 孩子变新鲜 (翻转不改 maxY, 上界仍成立)
    int mid = (l + r) >> 1;
    int lc = o << 1, rc = o << 1 | 1;
    bool okL = (ql <= mid);
    bool okR = (qr > mid);
    if (okL && okR) {
        ll ubL = ubOf(lc, l, mid, a, b, c);
        ll ubR = ubOf(rc, mid + 1, r, a, b, c);
        if (ubL >= ubR) {            // 先走更有希望的一边
            if (ubL > best) queryMax(lc, l, mid, ql, qr, a, b, c, best);
            if (ubR > best) queryMax(rc, mid + 1, r, ql, qr, a, b, c, best);
        } else {
            if (ubR > best) queryMax(rc, mid + 1, r, ql, qr, a, b, c, best);
            if (ubL > best) queryMax(lc, l, mid, ql, qr, a, b, c, best);
        }
    } else if (okL) {
        if (ubOf(lc, l, mid, a, b, c) > best)
            queryMax(lc, l, mid, ql, qr, a, b, c, best);
    } else {
        if (ubOf(rc, mid + 1, r, a, b, c) > best)
            queryMax(rc, mid + 1, r, ql, qr, a, b, c, best);
    }
}

// ---------------- 随机数产生器 ----------------
static const ll MOD = 998244353LL;
static const ll MUL = 100000005LL;
static const ll ADD = 20150609LL;
static ll xcur;

static inline ll nextRand() {
    xcur = (MUL * xcur + ADD) % MOD;
    return xcur / 100;
}

// ---------------- 快速输入 ----------------
static const int IBUF = 1 << 16;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

static const int OBUF = 1 << 16;
static char obuf[OBUF];
static int opos = 0;

static inline void flushOut() {
    if (opos) { fwrite(obuf, 1, opos, stdout); opos = 0; }
}

static inline void writeLL(ll v) {
    char tmp[24];
    int k = 0;
    if (v == 0) tmp[k++] = '0';
    else { while (v > 0) { tmp[k++] = (char)('0' + v % 10); v /= 10; } }
    if (opos + k + 1 > OBUF) flushOut();
    while (k > 0) obuf[opos++] = tmp[--k];
    obuf[opos++] = '\n';
}

int main() {
    ll t;
    if (!readInt(t)) return 0;
    n = (int)t;
    readInt(t); m = (int)t;
    readInt(t); xcur = t;

    for (int i = 1; i <= n; ++i) {
        ll r = nextRand();
        initY[i] = (int)(r % 100001);
    }
    build(1, 1, n);

    for (int op = 0; op < m; ++op) {
        int c = gc();
        while (c != -1 && c != 'C' && c != 'R' && c != 'Q') c = gc();
        if (c == -1) break;
        if (c == 'C') {
            ll p = nextRand();
            ll y = nextRand();
            int pos = (int)(p % n) + 1;
            pointSet(1, 1, n, pos, (int)(y % 100001));
        } else if (c == 'R') {
            ll p1 = nextRand();
            ll q1 = nextRand();
            int u = (int)(p1 % n) + 1;
            int v = (int)(q1 % n) + 1;
            if (u > v) std::swap(u, v);
            rangeFlip(1, 1, n, u, v);
        } else { // 'Q'
            ll a, b, cc;
            readInt(a); readInt(b); readInt(cc);
            ll p1 = nextRand();
            ll q1 = nextRand();
            int u = (int)(p1 % n) + 1;
            int v = (int)(q1 % n) + 1;
            if (u > v) std::swap(u, v);
            ll best = -1;
            queryMax(1, 1, n, u, v, a, b, cc, best);
            if (best < 0) best = 0;
            writeLL(best);
        }
    }
    flushOut();
    return 0;
}
