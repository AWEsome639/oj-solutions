// LOJ-2606 「NOIP2012」借教室
// 题意：第 i 天有 r_i 间教室；m 份订单 (d,s,t) 依次生效，区间内每天扣 d。求第一个
//       无法满足的订单号（都不冲突输出 0）。n,m <= 1e6，r,d <= 1e9。
// 做法：可行性对「前 j 份订单」单调（前 j 可行 => 前 j-1 可行），二分答案 j；
//       判定用差分数组 O(n + j)，总 O((n+m) log m)。
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 1000005;

static int n, m;
static int r[MAXN];          // 每天可借教室数
static int d[MAXN], s[MAXN], t[MAXN];
static long long diff[MAXN + 2];

// ---------- 快速读入（流式重填缓冲区，支持任意大小输入）----------
static char ibuf[1 << 16];
static size_t ipos = 0, isize = 0;

static inline int gc() {
    if (ipos == isize) {
        isize = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (isize == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return sgn * x;
}


// 前 j 份订单是否全部可以满足
static bool feasible(int j) {
    memset(diff, 0, sizeof(long long) * (size_t)(n + 2));
    for (int i = 1; i <= j; i++) {
        diff[s[i]] += d[i];
        diff[t[i] + 1] -= d[i];
    }
    long long cur = 0;
    for (int day = 1; day <= n; day++) {
        cur += diff[day];
        if (cur > (long long)r[day]) return false;
    }
    return true;
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; i++) r[i] = readInt();
    for (int i = 1; i <= m; i++) {
        d[i] = readInt();
        s[i] = readInt();
        t[i] = readInt();
    }
    if (feasible(m)) {          // 全部订单都能满足
        printf("0\n");
        return 0;
    }
    int lo = 1, hi = m;         // 找到最小的不可行位置
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (feasible(mid)) lo = mid + 1;
        else hi = mid;
    }
    printf("-1\n%d\n", lo);
    return 0;
}
