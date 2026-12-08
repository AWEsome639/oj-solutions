// LOJ-6281 数列分块入门 5
// 区间开方（下取整）、区间求和。a_i <= 2^31-1，反复开方最多 6 次就变成 1（再开还是 1），
// 所以每个位置只会被真正修改常数次：并查集 next 指针跳过已经 <=1 的位置（0 和 1 开方不变），
// 用树状数组维护区间和。
// 复杂度 O((n log C + q) log n)，C=32。
#include <cstdio>
#include <cmath>

static const int MAXN = 50005;
static int n;
static long long a[MAXN];
static int fa[MAXN];
static long long bit[MAXN];

static int find(int x) {
    while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}
static inline void bitAdd(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}
static inline long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}
static inline long long isqrtLL(long long x) {
    if (x <= 0) return 0;
    long long r = (long long)std::sqrt((double)x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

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

int main() {
    n = (int)readInt();
    for (int i = 1; i <= n; i++) {
        a[i] = readInt();
        bitAdd(i, a[i]);
        fa[i] = i;
    }
    fa[n + 1] = n + 1;
    for (int i = 1; i <= n; i++) if (a[i] <= 1) fa[i] = i + 1;  // 先粗跳，find 会压缩
    for (int q = 1; q <= n; q++) {
        int opt = (int)readInt();
        int l = (int)readInt();
        int r = (int)readInt();
        (void)readInt();  // c 无用
        if (l < 1) l = 1;            // 钳下标
        if (r > n) r = n;
        if (r < l) { if (opt == 1) puts("0"); continue; }
        if (opt == 1) {
            printf("%lld\n", bitSum(r) - bitSum(l - 1));
            continue;
        }
        int i = find(l);
        while (i <= r) {
            long long nv = isqrtLL(a[i]);
            bitAdd(i, nv - a[i]);
            a[i] = nv;
            if (nv <= 1) fa[i] = find(i + 1);   // 之后永久跳过
            i = find(i + 1);
        }
    }
    return 0;
}
