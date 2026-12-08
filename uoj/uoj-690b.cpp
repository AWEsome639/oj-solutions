// UOJ #690 【NOIP2021】方差   ——   uoj-690b.cpp（标准 IO + main，非函数式）
//
// 路线（抄路线不抄代码；prose 与公式冲突处以自己推导为准，见 md 第 5 节）：
//  1) d_i = a_{i+1} - a_i (1<=i<n)。一次操作 a_i <- a_{i-1}+a_{i+1}-a_i (1<i<n)：
//         d'_{i-1} = a_i - a_{i-1} = d_i ,  d'_i = a_{i+1} - a_i = d_{i-1}
//     即恰好交换相邻差分；相邻交换生成全排列 => 可达 = 固定 a_1、d 的任意排列。
//     （易错点：sum a 不守恒，守恒的是 a_1 与差分多重集。）
//  2) n^2*Var = n*sum a_i^2 - (sum a_i)^2 = sum_{i<j}(a_j-a_i)^2
//            = sum_{所有区间}(区间内 d 之和)^2 ，只依赖 d 的排列。
//  3) 结构：最优排列必为「谷形」= 把 d 升序后，从最小的开始，逐个放到当前差分块的左端或右端。
//     等价说法：值域上每次在「当前最小值的下方」或「当前最大值的上方」添一个新元素。
//  4) DP：状态 s = 当前所有数的相对和（相对当前最小值），dp[s] = min sum x_i^2。
//     span = 已放入差分之和（= 当前跨度），i = 当前元素个数。升序处理 c = d_i：
//        放上端：新元素 = span + c      s' = s + span + c   代价 += (span+c)^2
//        放下端：已存在 i 个元素整体 +c  s' = s + i*c        代价 += 2*s*c + i*c^2
//     （"整体 +c" 的平方和增量 = sum(x_j+c)^2 - sum x_j^2 = 2*s*c + i*c^2，其中 s/i 为更新前值。）
//  5) 答案为 min_s ( n*dp[s] - s^2 )。升序下 0 差分全在最前，此时所有数相等 =>
//     两个分支都是恒等操作，直接跳过（元素计数 i 仍照常前进）。
//  6) 复杂度：O(#(非零差分) * n * (a_n-a_1)) <= O(n^2 * 600)，但受子任务约束
//     (n<=1e4 时 a_i<=50；n<=400 时 a_i<=600) 实际约 1e7~1e8 次内层循环。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

static const long long INF = (long long)4e18;

// ---- 快速读入：最坏输入字节数 = 1(可省) + 5 + n*4 ≈ 40010 B (n<=1e4, a_i<=600) ----
// 缓冲区 1<<16 = 65536 B > 40010 B，一次性读入足够，不触发二次读。
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    if (ipos >= ilen) {           // 输入不足 => 明确失败，不静默截断
        fputs("input truncated\n", stderr);
        abort();
    }
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ipos++;
    }
    return x;
}

static void die(const char *msg) {
    fputs(msg, stderr);
    fputc('\n', stderr);
    abort();
}

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
    if (ilen <= 0) die("empty input");

    int n = readInt();
    if (n < 1 || n > 10000) die("n out of range");

    std::vector<int> a((size_t)n);
    for (int i = 0; i < n; i++) {
        a[(size_t)i] = readInt();
        if (a[(size_t)i] < 1 || a[(size_t)i] > 600) die("a_i out of range");
        if (i > 0 && a[(size_t)i] < a[(size_t)i - 1]) die("a not non-decreasing");
    }

    if (n == 1) { putchar('0'); putchar('\n'); return 0; }

    std::vector<int> d((size_t)(n - 1));
    for (int i = 0; i + 1 < n; i++) d[(size_t)i] = a[(size_t)i + 1] - a[(size_t)i];
    std::sort(d.begin(), d.end());               // 升序

    const long long span0 = (long long)(a[(size_t)n - 1] - a[0]);   // = sum d <= 599
    // 任意时刻 s = sum(相对最小值) <= 元素个数 * 跨度 <= n * span0
    const long long maxS = (long long)n * span0;
    std::vector<long long> dp((size_t)maxS + 1, INF);
    dp[0] = 0;

    long long lim = 0;    // 当前可达 s 的上界（单调不减）
    long long span = 0;   // 已放入差分之和 = 当前跨度
    for (int i = 1; i <= n - 1; i++) {          // i = 当前元素个数
        const int c = d[(size_t)(i - 1)];
        if (c == 0) continue;                   // 全 0 阶段：两分支均为恒等操作
        const long long ci = (long long)c * (long long)i;
        const long long cc = (long long)c * (long long)c * (long long)i;
        const long long up = span + c;          // 放上端时新元素的值（含之前所有差分）
        const long long limNext = lim + (ci > up ? ci : up);
        for (long long s = lim; s >= 0; s--) {  // 倒序原地更新（新状态严格大于旧状态）
            const long long cur = dp[(size_t)s];
            if (cur >= INF) continue;

            const long long nr = s + up;        // 放上端
            if (nr > maxS) die("dp index overflow (up)");
            const long long cr = cur + up * up;
            if (cr < dp[(size_t)nr]) dp[(size_t)nr] = cr;

            const long long nl = s + ci;        // 放下端
            if (nl > maxS) die("dp index overflow (low)");
            const long long cl = cur + 2 * s * (long long)c + cc;
            if (cl < dp[(size_t)nl]) dp[(size_t)nl] = cl;

            dp[(size_t)s] = INF;                // 旧层清空
        }
        if (limNext > maxS) die("lim overflow");
        lim = limNext;
        span += c;
    }

    long long ans = INF;
    for (long long s = 0; s <= lim; s++) {
        if (dp[(size_t)s] >= INF) continue;
        const long long val = (long long)n * dp[(size_t)s] - s * s;
        if (val < ans) ans = val;
    }
    if (ans == INF) die("no reachable state");
    if (ans < 0) die("negative answer");

    printf("%lld\n", ans);
    return 0;
}
