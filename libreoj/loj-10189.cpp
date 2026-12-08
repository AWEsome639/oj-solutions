// LOJ #10189 「一本通 5.6 练习 2」仓库建设 (ZJOI 2007 / BZOJ 1096)
// 斜率优化 DP, O(n)
//
//   dp[i] = min_{0 <= j < i} { dp[j] + C_i + sum_{k=j+1..i} P_k * (X_i - X_k) }
//
// 记 SP_i = sum_{k<=i} P_k, SX_i = sum_{k<=i} P_k * X_k, 展开得
//
//   dp[i] = C_i + X_i*SP_i - SX_i + min_j { dp[j] + SX_j - X_i*SP_j }
//
// 每个 j 是一条直线 y = m*x + b, m = -SP_j (随 j 单调不增), b = dp[j] + SX_j;
// 查询点 x = X_i 单调不减 => 单调队列维护下凸壳, 均摊 O(1), 总 O(n).
// 同斜率取截距小者; 叉积比较用 __int128 (long long 差值相乘可能溢出).
// 答案 dp[N]: 工厂 N 的产品只能运往编号更大的仓库, 故 N 处必有仓库.
//
// 输入保证中间结果在 long long 内; 实现内部统一用 __int128, 进一步免疫溢出.

#include <cstdio>
#include <cstdlib>

__extension__ typedef __int128 i128;

static const int IBUF = 1 << 20;
static char ibuf[IBUF];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = (c == '-');
    if (neg) c = gc();
    long long v = 0;
    while (c >= '0' && c <= '9') { v = (v << 3) + (v << 1) + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

static void printInt(i128 v) {
    if (v == 0) { putchar('0'); putchar('\n'); return; }
    bool neg = v < 0;
    if (neg) v = -v;
    char buf[64];
    int k = 0;
    while (v > 0) { buf[k++] = (char)('0' + (int)(v % 10)); v /= 10; }
    if (neg) putchar('-');
    while (k > 0) putchar(buf[--k]);
    putchar('\n');
}

static i128 *hm = NULL;   // 斜率
static i128 *hb = NULL;   // 截距
static int head = 0, tail = 0;  // 有效直线区间 [head, tail)

static inline i128 evalAt(int k, i128 x) { return hm[k] * x + hb[k]; }

// 斜率严格递减, 若 l_j 与相邻直线的交点次序颠倒则 l_j 永不为最优
static inline bool obsolete(int i, int j, i128 m, i128 b) {
    return (hb[j] - hb[i]) * (hm[j] - m) >= (b - hb[j]) * (hm[i] - hm[j]);
}

static inline void addLine(i128 m, i128 b) {
    if (tail > head && hm[tail - 1] == m) {  // 同斜率, 保留截距更小者
        if (hb[tail - 1] <= b) return;
        --tail;
    }
    while (tail - head >= 2 && obsolete(tail - 2, tail - 1, m, b)) --tail;
    hm[tail] = m;
    hb[tail] = b;
    ++tail;
}

static inline i128 queryMin(i128 x) {
    while (tail - head >= 2 && evalAt(head, x) >= evalAt(head + 1, x)) ++head;
    return evalAt(head, x);
}

int main() {
    long long n;
    if (!readInt(n)) return 0;
    if (n <= 0) { puts("0"); return 0; }

    hm = (i128 *)malloc(sizeof(i128) * (size_t)(n + 2));
    hb = (i128 *)malloc(sizeof(i128) * (size_t)(n + 2));
    if (!hm || !hb) return 1;

    i128 sp = 0, sx = 0, dp = 0;
    addLine(0, 0);  // j = 0
    for (long long i = 1; i <= n; ++i) {
        long long x, p, c;
        if (!readInt(x)) break;
        if (!readInt(p)) break;
        if (!readInt(c)) break;
        sp += p;
        sx += (i128)p * x;
        dp = (i128)c + (i128)x * sp - sx + queryMin(x);
        addLine(-sp, dp + sx);
    }
    printInt(dp);

    free(hm);
    free(hb);
    return 0;
}
