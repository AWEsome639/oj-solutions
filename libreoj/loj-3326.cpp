/*
 * LibreOJ #3326 「SNOI2020」字符串
 * ---------------------------------------------------------------------------
 * 题意
 *   给出两个长度为 n 的串 a,b。取各自全部 n-k+1 个长为 k 的子串，作为【可重集】
 *   A,B（样例中 B 里两个 aba 各算一份）。每次可以选 A 中一个串，把它的某个
 *   后缀改写成任意内容，代价 = 该后缀长度。求把可重集 A 变成 B 的最小总代价。
 *
 * 第一步：单个串 x 改成 y 的最小代价
 *   设 l = lcp(x,y)（最长公共前缀，0<=l<=k）。位置 l+1..k 必须被改动，而一次
 *   改动只能覆盖一个后缀；要覆盖位置 l+1，后缀起点 p 必须 <= l+1，代价
 *   k-p+1 >= k-l；取 p=l+1 一刀即可，代价恰为 k-l。改动更靠前只会更贵。所以
 *   cost(x,y) = k - lcp(x,y)。
 *
 * 第二步：问题化成二分图匹配
 *   需要给每个 A 元素配一个不同的 B 元素，总代价 = m*k - Σ lcp，
 *   其中 m = n-k+1。于是【最小化总代价 <=> 最大化匹配对的 lcp 之和】。
 *
 * 第三步：把 lcp 变成 trie 上的祖先计数（贪心/树形 DP 的核心）
 *   把 A、B 的所有长为 k 的子串插入同一棵前缀树（深度 1..k）。两串的 lcp
 *   恰为二者 LCA 的深度。于是对任意匹配，
 *       Σ lcp = Σ_{节点 v, 深度 1..k} #{匹配对 (x,y): x,y 都在 v 子树内}
 *             <= Σ_v min(cA(v), cB(v)),
 *   其中 cA(v)/cB(v) 是 v 子树内 A/B 元素个数。
 *
 *   可达性（贪心构造 + 归纳）：自底向上，每个节点把子树内"尚未配对的"A、B
 *   元素两两配对。归纳假设子树 v 处理完后，子树内已配对数 = min(cA(v),cB(v))：
 *   设各孩子处理完的剩余量 remA(c)=max(cA(c)-cB(c),0)、remB(c)=max(cB(c)-cA(c),0)，
 *   在 v 处再配 min(ΣremA, ΣremB) 对。由
 *       Σ_c min(cA(c),cB(c)) + min(Σ_c remA, Σ_c remB) = min(Σ_c cA(c), Σ_c cB(c))
 *   （把"恰好在 v 结束的串"当作单元素孩子并入即可），得已配对数
 *   = min(cA(v),cB(v))。所有节点同时取到上界 => 贪心最优，且最大 lcp 和
 *   = Σ_v min(cA(v),cB(v))。
 *   答案 = m*k - Σ_v min(cA(v), cB(v))。
 *
 * 第四步：如何高效求 Σ_v min(cA,cB)
 *   把所有"从 a 的合法起点 0..n-k 出发的后缀"和"从 b 的合法起点出发的后缀"
 *   拼成一个串 s = a + '#' + b，做后缀数组 + LCP。压缩后缀树（= LCP 区间树）
 *   的一条边 [parent.depth+1, v.depth] 上，每个 trie 节点的子树集合都等于
 *   子树 v 的叶子集合（无分叉），故该边贡献
 *       (min(v.depth,k) - min(parent.depth,k)) * min(cA(v), cB(v))。
 *   深度超过 k 的部分截断（min(.,k)）；cA/cB 只统计起点在各自合法区间内的
 *   后缀（其余后缀不标记，贡献 min 后为 0，不影响正确性）。
 *   用单调栈按 SA 顺序增量建树（LCP 即新节点深度，弹栈时结算并合并计数），
 *   O(N) 完成。N = 2n+1 <= 300001。
 *
 * 复杂度：O(n log n)（后缀数组倍增 + 计数排序），O(n) 内存。
 * 正确性补充：所有被标记的后缀长度都 >= k（a 起点 i<=n-k 时 a 内剩余 n-i>=k，
 * b 同理），所以把 lcp 截到 k 不会跨过 '#' 边界，min(lcp,k) 就是两个 k 长子串
 * 的真实 lcp。
 *
 * 子任务覆盖表
 *   10%  n<=11          -> 本解法（一般算法，无特判）
 *   20%  n<=200         -> 同上
 *   20%  n<=2000        -> 同上
 *   10%  随机            -> 同上（SA 与深度无关，随机不影响）
 *   40%  n<=1.5e5       -> 同上，O(n log n)
 * ---------------------------------------------------------------------------
 * C++14，无 std::gcd/lcm/clamp/optional，无 int 移位 >= 32。
 */
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;   // 2*1.5e5 + 1

static int sa[MAXN], rk[MAXN], rk2[MAXN], lcpArr[MAXN], sa2[MAXN];

/* 后缀数组（倍增 + 计数排序）+ Kasai 求 lcp。
 * lcpArr[r] = LCP(sa[r-1], sa[r])，lcpArr[0] = 0。 */
static void buildSA(const string &s) {
    const int n = (int)s.size();
    {
        int cnt[256] = {0};
        for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
        for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;
        rk[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            rk[sa[i]] = rk[sa[i - 1]] + (s[sa[i]] != s[sa[i - 1]]);
    }
    for (int len = 1; len < n; len <<= 1) {
        int p = 0;
        for (int i = n - len; i < n; i++) sa2[p++] = i;          // 第二关键字为 -1
        for (int i = 0; i < n; i++)
            if (sa[i] >= len) sa2[p++] = sa[i] - len;            // 按第二关键字排序
        const int classes = rk[sa[n - 1]] + 1;
        vector<int> cnt(classes, 0);
        for (int i = 0; i < n; i++) cnt[rk[i]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[rk[sa2[i]]]] = sa2[i];
        rk2[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            const int x = sa[i - 1], y = sa[i];
            const bool same = (rk[x] == rk[y]) &&
                ((x + len < n ? rk[x + len] : -1) == (y + len < n ? rk[y + len] : -1));
            rk2[y] = rk2[x] + (!same);
        }
        memcpy(rk, rk2, sizeof(int) * n);
        if (rk[sa[n - 1]] == n - 1) break;                        // 已全不同
    }
    lcpArr[0] = 0;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (rk[i] == 0) { h = 0; continue; }
        const int j = sa[rk[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcpArr[rk[i]] = h;
        if (h) h--;
    }
}

struct StNode { int d; long long ca, cb; };
static StNode stk[MAXN];

int main() {
    int n = 0, k = 0;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    string a, b;
    {
        static char buf[MAXN];
        if (scanf("%s", buf) != 1) return 0;
        a = buf;
        if (scanf("%s", buf) != 1) return 0;
        b = buf;
    }
    if ((int)a.size() != n || (int)b.size() != n || k < 1 || k > n) return 0;

    string s;
    s.reserve(2 * n + 1);
    s += a;
    s.push_back('#');
    s += b;
    const int N = (int)s.size();
    buildSA(s);

    const int m = n - k + 1;          // 每边子串个数
    const int aEnd = n - k;                        // a 侧合法起点 0..n-k
    const int bBeg = n + 1, bEnd = n + 1 + n - k;  // b 侧合法起点

    auto mark = [&](int pos, long long &ca, long long &cb) {
        if (pos <= aEnd) ca = 1;                    // 只可能是 a 侧（pos>=0）
        else if (pos >= bBeg && pos <= bEnd) cb = 1;
    };

    /* 单调栈增量建压缩后缀树。栈中是当前后缀的祖先链（depth 严格递增）。
     * 处理 SA 第 i 个后缀，l = LCP(sa[i-1], sa[i])：所有 depth > l 的祖先
     * 都已封闭，弹栈并结算；其父节点深度为 max(l, 弹后栈顶深度)。 */
    int top = 0;
    long long sum = 0;               // Σ_v min(cA,cB)
    stk[0].d = 0; stk[0].ca = stk[0].cb = 0;
    top = 1;
    for (int i = 0; i < N; i++) {
        const int l = (i == 0) ? 0 : lcpArr[i];
        long long ca = 0, cb = 0;
        mark(sa[i], ca, cb);
        long long accA = 0, accB = 0;    // 属于深度 l 节点的子树计数
        /* 1) 弹掉所有深度 > l 的已封闭节点：结算其深度区间贡献，计数并回父节点。
         *    若父节点仍在栈上（深度 > l），直接并进去；否则父节点是即将出现的
         *    深度 l 节点，先攒进 acc。 */
        while (top > 1 && stk[top - 1].d > l) {
            const StNode v = stk[--top];
            if (stk[top - 1].d > l) {
                const int pd = stk[top - 1].d;
                const int hd = std::min(v.d, k) - std::min(pd, k);
                if (hd > 0) sum += (long long)hd * std::min(v.ca, v.cb);
                stk[top - 1].ca += v.ca; stk[top - 1].cb += v.cb;
            } else {
                const int hd = std::min(v.d, k) - std::min(l, k);
                if (hd > 0) sum += (long long)hd * std::min(v.ca, v.cb);
                accA += v.ca; accB += v.cb;
            }
        }
        /* 2) 深度 l 的节点（已存在则并入 acc，否则新建）。 */
        if (stk[top - 1].d < l) {
            stk[top].d = l; stk[top].ca = accA; stk[top].cb = accB; top++;
        } else {
            stk[top - 1].ca += accA; stk[top - 1].cb += accB;
        }
        /* 3) 当前后缀长度 L >= l。L > l 时必须把叶节点单独入栈（深度 L），
         *    否则之后在 (l, L] 之间新建的祖先会漏掉它的计数；L == l 时后缀正好
         *    终止在 l 节点上，直接计入该节点。 */
        const int L = N - sa[i];
        if (L > l) {
            stk[top].d = L; stk[top].ca = ca; stk[top].cb = cb; top++;
        } else {
            stk[top - 1].ca += ca; stk[top - 1].cb += cb;
        }
    }
    while (top > 1) {                             // 收尾：剩余祖先深度链
        const StNode v = stk[--top];
        const int pd = stk[top - 1].d;
        const int hd = std::min(v.d, k) - std::min(pd, k);
        if (hd > 0) sum += (long long)hd * std::min(v.ca, v.cb);
        stk[top - 1].ca += v.ca; stk[top - 1].cb += v.cb;
    }

    const long long ans = (long long)m * k - sum;
    printf("%lld\n", ans);
    return 0;
}
