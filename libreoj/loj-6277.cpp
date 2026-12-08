// LOJ-6277 数列分块入门 1
// 区间加 c、单点查 a_r。用差分数组 d[i]=a[i]-a[i-1]：区间加 => d[l]+=c, d[r+1]-=c；
// 单点查 => 前缀和 sum(d[1..r])。前缀和用树状数组维护，O(log n) 每次。
// n<=5e4，TL 100ms。中间值可能超出 int，全程 long long。
#include <cstdio>

static const int MAXN = 50005;
static int n;
static long long bit[MAXN + 2];

static inline void bitAdd(int i, long long v) {
    for (; i <= n + 1; i += i & -i) bit[i] += v;
}
static inline long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

// 快读（含负数）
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
    long long prev = 0;
    for (int i = 1; i <= n; i++) {
        long long a = readInt();
        bitAdd(i, a - prev);      // 差分 d[i] = a[i]-a[i-1]（a[0]=0）
        prev = a;
    }
    for (int q = 1; q <= n; q++) {
        int opt = (int)readInt();
        int l = (int)readInt();
        int r = (int)readInt();
        long long c = readInt();
        if (opt == 0) {
            // [l,r] += c  (l,r 为 1 下标；题面样例里 l 可能是 0，钳一下防 BIT 下标 0 死循环)
            if (l < 1) l = 1;
            if (r > n) r = n;
            if (l <= r) { bitAdd(l, c); bitAdd(r + 1, -c); }
        } else {
            // 询问 a_r（l 与 c 忽略）
            if (r < 1) r = 1;
            if (r > n) r = n;
            printf("%lld\n", bitSum(r));
        }
    }
    return 0;
}
