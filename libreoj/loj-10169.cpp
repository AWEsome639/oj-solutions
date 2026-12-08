// LibreOJ #10169 「一本通 5.3 练习 4」数字计数
// 原题：ZJOI 2010。给定 1 <= a <= b <= 1e12，统计 [a, b] 内所有整数的十进制表示中，
// 数码 0..9 各出现多少次，输出一行 10 个数。
//
// ---------------------------------------------------------------------------
// 一、化区间为前缀
//   记 f(N) = 1..N 的十进制表示（无前导零）里每个数码的出现次数，则
//       answer[d] = f(b)[d] - f(a-1)[d]
//   a >= 1 时 a-1 >= 0；a = 0 时 a-1 = -1，f(N) 显式定义为 N <= 0 时全 0
//   （[1, N] 无正整数，本来就没有数码可数），不是把输入 clamp 到边界。
//
// 二、状态设计
//   dfs(pos, started) 表示"已经填好前 pos 位，接下来自由填后缀（不受 N 约束）"。
//     pos     —— 当前要填下标 pos 的位（高位在前，共 L 位，L = N 的位数）
//     started —— 前缀里是否已经出现过非零数码，即这个数是否已经"开始"
//   返回值 Node { ways, cnt[10] }：
//     ways   —— 后缀的填法数（没有前导零约束时就是 10^(剩余位数)）
//     cnt[d] —— 所有这 ways 种后缀拼成的数中，数码 d 在【真实数码位】上出现的总次数
//   合并时：先累加子状态的 cnt 与 ways，若本位 x 是真实数码，再加 cnt[x] += ways(后缀)。
//   这是"把每位数码的贡献按重数摊到每个填法上"的计数，不重不漏。
//
// 三、前导零与 0 的计数（自己推的，最容易错的地方）
//   1) 数字按规范写法表示（15 写成 "15"，不是 "0015"）。固定 L 位补零后，短数的高位
//      全是前导零，它们不是这个数的数码。判据：本位 x 计入 cnt[x] 当且仅当
//          started || x != 0
//      这条对 d = 0 同样成立。若漏掉 started 判据，15 会被当成 "0015" 多算两个 0，
//      0 的计数系统性偏大（且位数越多偏得越多），其他 9 个非零数码不受影响 ——
//      这正是对拍时"只有 0 列错"的典型症状。
//   2) 数码 0 出现在"开始"之后：105 的中间、10 的末位都算，前导零不算。
//      即 0 的合法性由"前缀是否已开始"决定，而不是由"本位是否为 0"决定。
//   3) 全零那个数（每一位都是前导零，started 始终 false）没有真实数码，贡献 0。
//      于是 dfs 覆盖 0..N 时，唯一被特殊对待的是 0 本身；而 0 不等于任何正整数，
//      所以 f(N) 恰好就是 [1, N] 的计数。这是本实现选的口径：
//          "0 记作没有数码" => f(N) = count(1..N)。
//      另一种等价口径是"0 记作一个 0"（g(N) = count(0..N) = f(N) + [d==0]）：
//      作差时 0 在 [0, b] 与 [0, a-1] 中各出现一次，两个 [d==0] 互相抵消，
//      g(b)-g(a-1) 仍等于 f(b)-f(a-1)。两种口径都对，本实现取第一种以免多减常数。
//
// 四、tight 的处理
//   "贴着 N 的精确前缀"只有一条链，不需要进记忆化：在主循环里 O(L) 沿这条链走，
//   每到一位枚举"第一个比 N 小的位置"取 x < lim，后缀交给 dfs 自由填；
//   同时用 preReal[10] 记住这条链上已经确定的真实数码，因为每个后缀填法都要把它
//   连同后缀一起数一遍：res[d] += cnt[d] + preReal[d] * ways。
//   循环结束后 preReal 就是 N 自己的数码，再补一次即得到 [1, N] 全部计数。
//   free 状态只有 (pos, started) 共 2L 个，记忆化后每个只算一次。
//
// 五、复杂度
//   状态 O(2L)；每个状态枚举 10 个分支、合并 10 个数码 => O(200 L)。
//   L <= 13，两次 f 调用，常数极小；空间 O(2L*10)。
//   计数规模：1..1e12 中单个数码约 1.2e12 次，超过 int，全部用 long long；
//   全程不做位移，规避 "int >> b（b >= 32）" 类 UB。
// ---------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long ways;     // 后缀填法数
    long long cnt[10];  // 这些填法里各数码在真实数码位上出现的总次数
};

int D[16];  // N 的各位，D[0] 是最高位
int L;      // N 的位数

bool vis[16][2];
Node memo[16][2];

// 自由填 pos..L-1 位（tight = false 的子树），started 含义见文件头。
Node dfs(int pos, int started) {
    if (pos == L) {  // 填完：1 种填法，没有新增数码
        Node r;
        r.ways = 1;
        memset(r.cnt, 0, sizeof(r.cnt));
        return r;
    }
    if (vis[pos][started]) return memo[pos][started];

    Node r;
    r.ways = 0;
    memset(r.cnt, 0, sizeof(r.cnt));
    for (int x = 0; x <= 9; ++x) {
        int nst = started || (x != 0);
        Node s = dfs(pos + 1, nst);
        r.ways += s.ways;
        for (int d = 0; d < 10; ++d) r.cnt[d] += s.cnt[d];
        // 本位 x 是否为真实数码：started 为真，或 x 非零；两种情况 nst 都为真
        if (nst) r.cnt[x] += s.ways;
    }
    vis[pos][started] = true;
    memo[pos][started] = r;
    return r;
}

// f(N) = 1..N 中数码 0..9 的出现次数；N <= 0 时返回全 0（区间为空，无正整数）。
array<long long, 10> f(long long N) {
    array<long long, 10> res;
    res.fill(0);
    if (N <= 0) return res;

    L = 0;
    for (long long t = N; t > 0; t /= 10) D[L++] = (int)(t % 10);  // 先得低位
    reverse(D, D + L);                                            // 再翻成高位在前
    memset(vis, 0, sizeof(vis));

    long long preReal[10] = {0};  // 贴着 N 的前缀中，真实数码各出现几次
    int preStarted = 0;

    for (int pos = 0; pos < L; ++pos) {
        int lim = D[pos];
        for (int x = 0; x < lim; ++x) {  // 本位第一次比 N 小，后缀自由
            int nst = preStarted || (x != 0);
            Node s = dfs(pos + 1, nst);
            for (int d = 0; d < 10; ++d)
                res[d] += s.cnt[d] + preReal[d] * s.ways;  // 前缀数码要跟着每个后缀数一遍
            if (nst) res[x] += s.ways;                     // 本位的贡献
        }
        if (preStarted || lim != 0) ++preReal[lim];  // 继续贴着 N 走一位
        preStarted = preStarted || (lim != 0);
    }
    for (int d = 0; d < 10; ++d) res[d] += preReal[d];  // N 自己还没算进去
    return res;
}

int main() {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 1;
    array<long long, 10> hi = f(b), lo = f(a - 1);
    for (int d = 0; d < 10; ++d) {
        printf("%lld", hi[d] - lo[d]);
        putchar(d == 9 ? '\n' : ' ');
    }
    return 0;
}
