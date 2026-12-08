// LOJ-6280 数列分块入门 4
// 区间加 c、区间求和 mod (c+1)。两个树状数组做「区间加 + 区间和」：
//   维护差分 d[i]，sum(a[1..x]) = sum_{i<=x} d[i]*(x-i+1) = (x+1)*S1(x) - S2(x)
//   其中 S1 = sum d[i]，S2 = sum i*d[i]；区间加 => d[l]+=v, d[r+1]-=v 两处单点改。
// 值和可能到 5e18 量级，用 __int128 累加；输出按 C++ 截断取余（ans 可为负，见题面 -2^31~2^31-1）。
#include <cstdio>

static const int MAXN = 50005;
static int n;
static __int128 t1[MAXN + 2], t2[MAXN + 2];

static inline void add(long long i0, __int128 v) {
    for (long long i = i0; i <= n + 1; i += i & -i) { t1[i] += v; t2[i] += v * i0; }
}
// 返回 sum_{i<=x} d[i]*(x-i+1)
static inline __int128 prefixSum(long long x) {
    __int128 s1 = 0, s2 = 0;
    for (long long i = x; i > 0; i -= i & -i) { s1 += t1[i]; s2 += t2[i]; }
    return s1 * (x + 1) - s2;
}
static inline void rangeAdd(int l, int r, long long v) { add(l, v); add(r + 1, -v); }

static char buf[1 << 22];
static int bufLen, bufPos;
static inline int gc() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}
static inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}
static void printInt128(__int128 v) {
    if (v == 0) { putchar('0'); putchar('\n'); return; }
    if (v < 0) { putchar('-'); v = -v; }
    char s[64];
    int k = 0;
    while (v > 0) { s[k++] = char('0' + (int)(v % 10)); v /= 10; }
    while (k > 0) putchar(s[--k]);
    putchar('\n');
}

int main() {
    n = (int)readInt();
    for (int i = 1; i <= n; i++) {
        long long a = readInt();
        rangeAdd(i, i, a);        // 初值按单点加写入差分
    }
    for (int q = 1; q <= n; q++) {
        int opt = (int)readInt();
        int l = (int)readInt();
        int r = (int)readInt();
        long long c = readInt();
        if (opt == 0) {
            if (l < 1) l = 1;            // 钳下标：BIT 下标 0 会死循环
            if (r > n) r = n;
            if (l <= r) rangeAdd(l, r, c);
        } else {
            if (l < 1) l = 1;
            if (r > n) r = n;
            if (r < l) { puts("0"); continue; }
            __int128 s = prefixSum(r) - prefixSum(l - 1);
            long long mod = c + 1;            // c 可为 -2^31，c+1 用 long long 防溢出
            if (mod == 0) { printInt128(s); continue; }  // 题面不会给 c=-1，兜底不崩
            printInt128(s % mod);
        }
    }
    return 0;
}
