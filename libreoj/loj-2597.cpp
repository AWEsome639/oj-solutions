// LOJ-2597 「NOIP2011」选择客栈
// 题意：n 家客栈，第 i 家色调 color_i、咖啡店最低消费 w_i。选两家色调相同、位置 j<k，
//       要求 [j,k] 内存在某家咖啡店最低消费 <= p。求方案数。n <= 2e6, k <= 1e4。
// 做法：设 L = 满足 w<=p 的最右位置（<= 当前 i，没有则 0），则 [j,k] 内有合格咖啡店
//       <=> j <= L。对每个 k 统计「色调相同且 j <= min(L,k-1)」的 j 个数即可。
//       cnt[c] 维护「位置 <= L 中色调 c 的个数」；L 前进到 i 时把 L+1..i 补进 cnt
//       （均摊 O(n)，因为 L 只增不减）。
#include <cstdio>
#include <cstdlib>

static const int MAXK = 10005;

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


static int col[2000005];     // 每家客栈的色调（需要回扫补 cnt，故存下来）
static int cnt[MAXK];        // 位置 1..L 中各色调出现次数

int main() {
    int n = readInt(), k = readInt(), p = readInt();
    long long ans = 0;
    int L = 0;                       // 最近一家最低消费 <= p 的客栈位置
    for (int i = 1; i <= n; i++) {
        int c = readInt();
        int w = readInt();
        col[i] = c;
        if (w <= p) {                // L 前移到 i，把 (旧 L, i] 的色调补进 cnt
            for (int t = L + 1; t <= i; t++) cnt[col[t]]++;
            L = i;
        }
        // 合法同伴 j 必须 j <= L 且 j < i
        ans += (L == i) ? (long long)(cnt[c] - 1) : (long long)cnt[c];
    }
    printf("%lld\n", ans);
    return 0;
}
