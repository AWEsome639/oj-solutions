// LOJ 10127 「一本通 4.3 练习 1」最大数
// 原题：JSOI 2008 最大数
// 题意：初始序列为空，依次执行 m 个操作：
//   A t —— 在末尾追加 (t + lastans) mod p 这个数；
//   Q L —— 询问当前序列最后 L 个数的最大值，并令 lastans = 该答案。
//   其中 lastans 为「上一次询问的答案」，初值 0；第一个操作一定是添加操作。
// 做法：迭代版线段树，预先在叶子上开 m 个空位；末尾追加即单点赋值，
//       查询末尾 L 个数即区间 [n-L, n-1] 求最大值，均为 O(log m)。
// 复杂度：时间 O(m log m)，空间 O(m)。
// 数据：1 <= m <= 2e5，1 <= p <= 2e9，0 <= t < p；
//       注意 t + lastans 最大约 4e9，超出 int，必须用 long long 计算。
#include <cstdio>

static const int MAXM = 1 << 18;          // 262144 >= 2e5
static long long seg[MAXM << 1];          // 线段树，初始全 0（数值均非负，0 可作单位元）
static int N = 1;                         // 叶子数（2 的幂）

static const int BUFSZ = 1 << 16;
static char ibuf[BUFSZ], obuf[BUFSZ];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return ibuf[ipos++];
}

static inline bool readLL(long long &x) {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}

// 读操作符，跳过一切空白与残留字符
static inline int readOp() {
    int c = gc();
    while (c != EOF && c != 'A' && c != 'Q') c = gc();
    return c;
}

static inline void flushOut() {
    if (opos > 0) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}

static inline void writeInt(long long x) {
    if (opos + 32 > BUFSZ) flushOut();
    char tmp[24];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    else {
        bool neg = x < 0;
        unsigned long long u = neg ? (unsigned long long)(-x) : (unsigned long long)x;
        while (u) { tmp[len++] = (char)('0' + (int)(u % 10)); u /= 10; }
        if (neg) tmp[len++] = '-';
    }
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

// 单点赋值：把第 pos 个位置（0 起）设为 val
static inline void update(int pos, long long val) {
    int i = pos + N;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        long long a = seg[i << 1], b = seg[i << 1 | 1];
        seg[i] = a > b ? a : b;
    }
}

// 区间最大值，查询 [l, r)
static inline long long query(int l, int r) {
    long long res = 0;
    for (l += N, r += N; l < r; l >>= 1, r >>= 1) {
        if (l & 1) { if (seg[l] > res) res = seg[l]; l++; }
        if (r & 1) { --r; if (seg[r] > res) res = seg[r]; }
    }
    return res;
}

int main() {
    long long m = 0, p = 1;
    if (!readLL(m)) { flushOut(); return 0; }
    if (!readLL(p)) p = 1;
    if (m < 0) m = 0;
    if (p < 1) p = 1;

    N = 1;
    while (N < (int)m) N <<= 1;

    long long n = 0, lastans = 0;         // n = 当前序列长度
    for (long long i = 0; i < m; i++) {
        int c = readOp();
        if (c == EOF) break;
        long long x = 0;
        if (!readLL(x)) break;

        if (c == 'A') {
            long long val = ((x % p) + (lastans % p)) % p;
            update((int)n, val);
            n++;
        } else {
            long long L = x;
            if (L > n) L = n;             // 题面保证 L <= n，此处仅作防御
            if (L <= 0) { writeInt(0); lastans = 0; continue; }
            long long ans = query((int)(n - L), (int)n);
            writeInt(ans);
            lastans = ans;
        }
    }
    flushOut();
    return 0;
}
