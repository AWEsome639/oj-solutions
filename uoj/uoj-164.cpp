// UOJ #164 【清华集训2015】V
// 标准 IO（附件只有 v1/v2/v3 的 .in/.ans，无 xxx.h + grader.cpp），故含 main。
//
// 建模：底面积 1 m^2，水位 == 水量 a[i]。
//   t=1  区间 [l,r] 加 x            : v -> v + x
//   t=2  区间 [l,r] 放水 x 秒       : v -> max(v - x, 0)
//   t=3  区间 [l,r] 与海连通        : v -> x
//   t=4  1V 电源接上下接口，输出电流倒数 = R = rho*L/S = a[y]
//   t=5  水渍高度 = 该位置历史最大值 max over time of a[y]
// 三者都能写成 v -> max(v + a, b)：
//   加 x     : (a,b) = ( x, -INF)
//   放水 x   : (a,b) = (-x, 0)
//   赋值 x   : (a,b) = (-INF, x)
// 变换可复合：T2 复合在 T1 之后 -> A=A1+A2, B=max(B1+A2,B2)。
// 历史最大值用同一套线性形式记录：hmax' = max(hmax, max(v+C, D))，
// 复合公式 C=max(C1, A1+C2), D=max(D1, B1+C2, D2)。
// 全部询问都是单点（y 是单点），因此树里只存 tag、不存区间和：
// 区间更新把 op 复合到 O(log n) 个整覆盖结点（下放保证：祖先 tag 恒比子孙新），
// 单点询问沿根到叶按 叶->根 顺序复合（子孙 tag 更旧）。
//
// 类型全部显式 include；不依赖任何隐式头文件。

#include <cstdio>
#include <algorithm>

typedef long long ll;

static const ll NEG = -(1LL << 60);

// 带 -INF 哨兵的加法：任一侧为哨兵则结果仍为哨兵
static inline ll sadd(ll x, ll y) {
    if (x == NEG || y == NEG) return NEG;
    return x + y;
}

struct Tag {
    ll a, b;  // 当前值： v -> max(v + a, b)
    ll c, d;  // 历史值： hmax -> max(hmax, max(v + c, d))，v 为本轮 tag 之前的值
};

static Tag *T;
static ll *ini;
static int S;  // 2 的幂，>= n

// t = u ∘ t （先 t 后 u）
static inline void compose(Tag &t, const Tag &u) {
    ll A = sadd(t.a, u.a);
    ll B = sadd(t.b, u.a);
    if (u.b > B) B = u.b;
    ll C = sadd(t.a, u.c);
    if (t.c > C) C = t.c;
    ll D = sadd(t.b, u.c);
    if (t.d > D) D = t.d;
    if (u.d > D) D = u.d;
    t.a = A; t.b = B; t.c = C; t.d = D;
}

// acc = acc ∘ t （先 t 后原 acc）：子孙 tag 更旧，先作用，故向叶走时挂到复合的右侧
static inline void post(Tag &acc, const Tag &t) {
    ll A = sadd(t.a, acc.a);
    ll B = sadd(t.b, acc.a);
    if (acc.b > B) B = acc.b;
    ll C = sadd(t.a, acc.c);
    if (t.c > C) C = t.c;
    ll D = sadd(t.b, acc.c);
    if (t.d > D) D = t.d;
    if (acc.d > D) D = acc.d;
    acc.a = A; acc.b = B; acc.c = C; acc.d = D;
}

static void update(int o, int l, int r, int ql, int qr, const Tag &op) {
    if (ql <= l && r <= qr) { compose(T[o], op); return; }
    Tag &t = T[o];
    // 非单位 tag 才下放。a==0 && b==NEG 时该 tag 对值与历史都无影响（见 md）
    if (t.a != 0 || t.b != NEG) {
        compose(T[o << 1], t);
        compose(T[o << 1 | 1], t);
        t.a = 0; t.b = NEG; t.c = NEG; t.d = NEG;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) update(o << 1, l, mid, ql, qr, op);
    if (qr > mid) update(o << 1 | 1, mid + 1, r, ql, qr, op);
}

// 单点：返回当前值 val 与历史最大值 hmx
static void query(int pos, ll &val, ll &hmx) {
    Tag acc;
    acc.a = 0; acc.b = NEG; acc.c = NEG; acc.d = NEG;
    int o = 1, l = 1, r = S;
    while (l < r) {
        post(acc, T[o]);           // 结点 tag 更旧，先作用于值
        int mid = (l + r) >> 1;
        if (pos <= mid) { o = o << 1; r = mid; }
        else { o = o << 1 | 1; l = mid + 1; }
    }
    post(acc, T[o]);               // 叶结点 tag
    ll v = ini[pos];
    val = sadd(v, acc.a);
    if (acc.b > val) val = acc.b;
    ll h = sadd(v, acc.c);
    if (v > h) h = v;
    if (acc.d > h) h = acc.d;
    hmx = h;
}

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline ll readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static char obuf[BUFSZ];
static int opos = 0;

static inline void flushOut() {
    if (opos > 0) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}

static inline void writeInt(ll x) {
    if (opos + 24 > BUFSZ) flushOut();
    if (x < 0) { obuf[opos++] = '-'; x = -x; }
    char tmp[24];
    int n = 0;
    if (x == 0) tmp[n++] = '0';
    while (x > 0) { tmp[n++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (n > 0) obuf[opos++] = tmp[--n];
    obuf[opos++] = '\n';
}

int main() {
    int n = (int)readInt();
    int m = (int)readInt();
    ini = new ll[(size_t)n + 2];
    for (int i = 1; i <= n; i++) ini[i] = readInt();

    S = 1;
    while (S < n) S <<= 1;
    T = new Tag[(size_t)2 * S];
    for (size_t i = 0; i < (size_t)2 * S; i++) {
        T[i].a = 0; T[i].b = NEG; T[i].c = NEG; T[i].d = NEG;
    }

    for (int q = 0; q < m; q++) {
        int t = (int)readInt();
        if (t == 1) {
            int l = (int)readInt(), r = (int)readInt();
            ll x = readInt();
            Tag op; op.a = x; op.b = NEG; op.c = x; op.d = NEG;
            update(1, 1, S, l, r, op);
        } else if (t == 2) {
            int l = (int)readInt(), r = (int)readInt();
            ll x = readInt();
            Tag op; op.a = -x; op.b = 0; op.c = -x; op.d = 0;
            update(1, 1, S, l, r, op);
        } else if (t == 3) {
            int l = (int)readInt(), r = (int)readInt();
            ll x = readInt();
            Tag op; op.a = NEG; op.b = x; op.c = NEG; op.d = x;
            update(1, 1, S, l, r, op);
        } else if (t == 4) {
            int y = (int)readInt();
            ll val, hmx;
            query(y, val, hmx);
            writeInt(val);
        } else {
            int y = (int)readInt();
            ll val, hmx;
            query(y, val, hmx);
            writeInt(hmx);
        }
    }
    flushOut();
    return 0;
}
