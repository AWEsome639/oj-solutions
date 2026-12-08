// UOJ #104. 【APIO2014】Split the sequence
// 标准 IO，需要 main。时间 2s，内存 256MB，n<=1e5，k<=min(n-1,200)。
//
// 模型（先写模型再写码）：
//   设最终分出的 k+1 块块和为 s_0..s_k。一次「把块 S 切成 A,B」得 sum(A)*sum(B)，
//   而 sum(A)*sum(B) 恰好枚举了所有「最终分别落在 A、B 两边的点对」的 a_i*a_j。
//   每对最终不在同一块的 (i,j) 在整个切分过程中恰被计一次（它们第一次被分开的那一刀），
//   故 总分 = sum_{i<j, 不同块} a_i*a_j = (S^2 - sum_b s_b^2) / 2，S = 全部元素和。
//   => 最大化总分 <=> 最小化各块块和平方和。
//
// DP：P[i] = a_1+...+a_i。f[j][i] = 把前 i 个元素恰好切成 j 块的最小块和平方和。
//   f[1][i] = P[i]^2
//   f[j][i] = min_{t < i} f[j-1][t] + (P[i]-P[t])^2
//           = P[i]^2 + min_t { (-2P[t]) * P[i] + ( f[j-1][t] + P[t]^2 ) }
//   a_i >= 0 => P 单调不减 => 斜率 m_t = -2P[t] 单调不增、询问 x = P[i] 单调不减，
//   于是单调队列 Convex Hull Trick 摊还 O(1) 每条线，总 O(nk) <= 2e7。
//   斜率相等（P[t] 相同，即中间全是 0）时保留截距更小者；交点比较全用 __int128 精确整数。
//   还原：par[j][i] = argmin t，从 j=k+1 倒推 k 个切点，按升序输出（题目样例即升序）。
//
// 硬约束：main 只读 stdin；输入超限直接 abort()；不依赖本地耗时。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>

typedef long long ll;
typedef __int128 i128;

static const int MAXN = 100000 + 5;
static const int MAXK = 205; // k <= 200 => j <= 201

static int n, k;
static int a[MAXN];
static ll P[MAXN];

static int par[MAXK][MAXN]; // 约 82MB
static ll dpPrev[MAXN], dpCur[MAXN];

// 单调队列（长度 n 足够：每层最多 n 条线）
static ll hm[MAXN], hb[MAXN];
static int hidx[MAXN];
static int head, tail;

static inline i128 v128(ll m, ll b, ll x) { return (i128)m * x + (i128)b; }

// 新线斜率严格不大于队尾（斜率非增）
static inline void addLine(ll m, ll b, int idx) {
    // 同斜率：留截距更小者
    if (tail > head && hm[tail - 1] == m) {
        if (hb[tail - 1] <= b) return;
        tail--;
    }
    while (tail - head >= 2) {
        // A = tail-2, B = tail-1, C = new; mA > mB > mC（同为非增，且同斜率已处理）
        ll mA = hm[tail - 2], bA = hb[tail - 2];
        ll mB = hm[tail - 1], bB = hb[tail - 1];
        // x_AB = (bB-bA)/(mA-mB), x_BC = (b-bB)/(mB-m)
        // B 无用 <=> x_AB >= x_BC <=> (bB-bA)*(mB-m) >= (b-bB)*(mA-mB)
        i128 lhs = (i128)(bB - bA) * (i128)(mB - m);
        i128 rhs = (i128)(b - bB) * (i128)(mA - mB);
        if (lhs >= rhs) tail--;
        else break;
    }
    hm[tail] = m;
    hb[tail] = b;
    hidx[tail] = idx;
    tail++;
}

// 询问 x；x 单调不减 => 指针只前进
static inline ll query(ll x, int &who) {
    while (tail - head >= 2 && v128(hm[head + 1], hb[head + 1], x) <= v128(hm[head], hb[head], x)) head++;
    who = hidx[head];
    return hm[head] * x + hb[head];
}

// ---- 快速 IO ----
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}
static bool readUInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    ll v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        if (v > 4000000000LL) abort(); // 越界
        c = gc();
    }
    out = v;
    return true;
}

static char obuf[1 << 16];
static int opos = 0;
static inline void flushOut() { fwrite(obuf, 1, opos, stdout); opos = 0; }
static inline void wch(char c) { if (opos == (int)sizeof(obuf)) flushOut(); obuf[opos++] = c; }
static void writeLL(ll v) {
    char t[24];
    int tp = 0;
    if (v == 0) { wch('0'); return; }
    while (v > 0) { t[tp++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (tp > 0) wch(t[--tp]);
}
static void writeInt(int v) {
    if (v == 0) { wch('0'); return; }
    char t[16];
    int tp = 0;
    while (v > 0) { t[tp++] = (char)('0' + v % 10); v /= 10; }
    while (tp > 0) wch(t[--tp]);
}

int main() {
    long long t;
    if (!readUInt(t)) return 0;
    if (t < 1 || t > MAXN - 2) abort(); // n 越界
    n = (int)t;
    if (!readUInt(t)) abort();
    if (t < 0 || t > n - 1) abort(); // 要求 k+1 <= n
    if (t > 200) abort();            // 题面 k <= min(n-1,200)（子任务 4-6）；超过即越界
    k = (int)t;
    for (int i = 1; i <= n; i++) {
        long long v;
        if (!readUInt(v)) abort();
        if (v > 10000) abort(); // 题面 a_i <= 1e4
        a[i] = (int)v;
    }

    P[0] = 0;
    for (int i = 1; i <= n; i++) P[i] = P[i - 1] + a[i];

    if (k == 0) { // 题面保证 k>=1；此处仅为健壮
        writeLL(0);
        wch('\n');
        wch('\n');
        flushOut();
        return 0;
    }

    // j = 1
    for (int i = 1; i <= n; i++) { dpPrev[i] = P[i] * P[i]; par[1][i] = 0; }

    const int K = k + 1; // 块数
    for (int j = 2; j <= K; j++) {
        head = tail = 0;
        for (int i = j; i <= n; i++) {
            int tt = i - 1;
            addLine(-2LL * P[tt], dpPrev[tt] + P[tt] * P[tt], tt);
            int who;
            ll best = query(P[i], who);
            dpCur[i] = P[i] * P[i] + best;
            par[j][i] = who;
        }
        for (int i = j; i <= n; i++) dpPrev[i] = dpCur[i];
    }

    ll S = P[n];
    ll ans = (S * S - dpPrev[n]) / 2; // 恒为偶数

    writeLL(ans);
    wch('\n');
    // 倒推切点：i = n, j = K..2, par[j][i]
    static int cuts[MAXK];
    int cnt = 0, i = n;
    for (int j = K; j >= 2; j--) {
        int tt = par[j][i];
        if (tt <= 0 || tt >= i) abort(); // 还原必须严格下降
        cuts[cnt++] = tt;
        i = tt;
    }
    if (cnt != k) abort();
    // cuts[] 现在是降序，反转成升序输出（样例即升序）
    for (int x = 0; x < cnt / 2; x++) { int tmp = cuts[x]; cuts[x] = cuts[cnt - 1 - x]; cuts[cnt - 1 - x] = tmp; }
    for (int x = 0; x < cnt; x++) {
        if (x) wch(' ');
        writeInt(cuts[x]);
    }
    wch('\n');
    flushOut();
    return 0;
}
