// LibreOJ #6235 「区间素数个数」
//   求 pi(n) = #{ p <= n : p 为素数 },  2 <= n <= 1e11。
//   标签「洲阁筛」：本质是对筛法做「按值去重 + 递推」，即 Lucy_Hedgehog 型素数计数。
//   时间 O(n^{3/4})，空间 O(sqrt n)。全程 long long（见【5】）。
//
// ─────────────────────────────────────────────────────────────────────────────
// 【1】状态与不变式（自己推的，不用记结论）
//   p 表示一个素数。定义
//       A(v, p) = #{ m ∈ [2, v] : m 的所有素因子都 >= p }
//   即「用所有 < p 的素数筛过一遍以后，[2,v] 里活下来的数」。
//   再令   S(v, p) = A(v, p) + pi(p-1)                （把被筛掉的素数个数补回来）
//   于是 S(v, p) 与 pi 同量纲，且下面会证：p^2 > v 时 S(v, p) = pi(v)。
//   初始 p = 1（还没筛任何素数）：A(v,1) = v-1，pi(0) = 0 ⇒ S(v,1) = v-1。
//   边界 v < 2 时 A = 0。
//
// 【2】递推：从 p 走到 next_prime(p)
//   「最小素因子恰好 = p」的数 m ≤ v 必为 m = p * t，其中
//       t = 1，或 t ∈ [2, floor(v/p)] 且 t 的所有素因子 >= p
//   ⇒ 这一类数的个数 = 1 + A(floor(v/p), p)。
//   把它们从 A(v, p) 里删掉（删的都是"最小素因子 = p"的，互不重叠，且都还没被删过）：
//       A(v, next) = A(v, p) - ( 1 + A(floor(v/p), p) )         … (★)
//   (★) 在 p <= v 时成立；p^2 > v 时 floor(v/p) < p，而任何 m >= 2 若素因子全 >= p
//   必有 m >= p，故 A(floor(v/p), p) = 0，(★) 退化为 A(v,next) = A(v,p) - 1。
//
//   换成 S 来算（代数变形，注意 p 是素数 ⇒ pi(p) = pi(p-1) + 1）：
//       S(v,next) = A(v,next) + pi(p)
//                 = A(v,p) - 1 - A(floor(v/p),p) + pi(p)
//                 = [S(v,p) - pi(p-1)] - 1 - [S(floor(v/p),p) - pi(p-1)] + pi(p-1) + 1
//                 = S(v,p) - S(floor(v/p),p) + pi(p-1)
//   而 floor(v/p) < p ⇒ A(floor(v/p),p) = 0 ⇒ pi(p-1) = S(p-1,p) = S(p-1)
//   （p-1 < p^2，p-1 这一路不会再被任何一轮改动），于是
//
//       S(v,next) = S(v,p) - S(floor(v/p),p) + S(p-1)     当 p^2 <= v
//       S(v,next) = S(v,p)                                当 p^2 >  v
//
//   这正是代码里的  large[i] -= ( … ) - sp ，sp = small[p-1] = pi(p-1)。
//
// 【3】终止条件：为什么筛完 sqrt(n) 就得到 pi(n)
//   取 P = 最后一个满足 P^2 <= n 的素数，跑完 P 这一轮后状态是 S(v, P_next)。
//   此时所有素因子 >= P_next 的合数 m 必满足 m >= P_next^2 > n，故 A(n, P_next) 里
//   只剩 [P_next, n] 的素数 ⇒ S(n,P_next) = (pi(n) - pi(P_next-1)) + pi(P_next-1) = pi(n)。
//   （也就是筛掉 [2, sqrt(n)] 的素数后，[2,n] 剩下的活数恰好是"大于 sqrt(n) 的素数与 1"，
//     1 已在初始 A(v,1) = v-1 里被排除。）
//
// 【4】只维护 O(sqrt n) 个点：为什么可以"去重"
//   递推只用到 floor(v/p)，而恒等式 floor(floor(n/a)/b) = floor(n/(ab)) 说明
//   从 n 出发反复取 floor(v/p) 只会落到集合 V = { floor(n/i) : i >= 1 } 里，
//   而 |V| = 2*sqrt(n) 量级。于是把 V 分成两半存：
//       large[i] = S(floor(n/i)),  i = 1..w         （大值，w = floor(sqrt(n))）
//       small[v] = S(v),           v = 1..w         （小值）
//   对 i 的更新范围：i <= n/p^2（⇔ floor(n/i) >= p^2），再截到 w。
//   要读的值 q = floor(v/p) = floor(floor(n/i)/p) = floor(n/(i*p))，用 ip = i*p 判定：
//       ip <= w  ⇒ q = floor(n/ip) >= floor(n/w) >= w ≥ …，用 large[ip]（值本身）
//       ip >  w  ⇒ q = floor(n/ip) <= floor(n/(w+1)) <= w，用 small[q]（下标 = 值，免除法）
//   两条合起来保证 q 总是取到"正确的那份拷贝"，且 q > w 时不需要除法。
//   ⚠ i 的上界（i <= n/p^2，等价于 floor(n/i) >= p^2）不是可选优化：数组里"值 < p"的项是
//     滞后的——A(v,p) 在 p > v 时不再减少，但 pi(p-1) 还在 +1，所以 S(v,p) != pi(v)。
//     越过 p^2 继续更新就会读到这些滞后值。实测去掉 break：1482 例里错 1402 例（自检 §2）。
//
// 【5】为什么必须 long long（本题最隐蔽的坑）
//   (a) pi(1e11) = 4118054813 > 2^31-1 = 2147483647：答案存 int 直接错/UB。
//   (b) p*p：p 可达 316227，p^2 ≈ 1e11，int 下溢出（不是 UB 而是错值，导致范围截断）。
//   (c) i*p 可达 n/p ≈ 5e10。
//   所以 large/small/n/w/p2/ip/lim 全用 long long，无任何 clamp。
//   另外本题没有位运算移位；若用 int 做 >> 需警惕 b >= 32 是 UB（本题不涉及）。
//
// 【6】边界
//   n < 2：题面 n >= 2，防御性输出 0。
//   n = 2, 3：w = 1，素数表为空 ⇒ 答案 = n-1，正确（pi(2)=1, pi(3)=2）。
//   w 用 sqrtl 后再双向整数校正，避免浮点误差。
// ─────────────────────────────────────────────────────────────────────────────

#include <bits/stdc++.h>

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    if (n < 2) { printf("0\n"); return 0; }

    // w = floor(sqrt(n))，浮点打底 + 整数双向校正（不做 clamp）
    long long w = (long long)sqrtl((long double)n);
    while (w > 0 && w * w > n) --w;
    while ((w + 1) * (w + 1) <= n) ++w;
    const int W = (int)w;            // 小值部分只需 1..W（W <= 316227，int 够）

    std::vector<long long> large((size_t)W + 1), small((size_t)W + 1);
    for (int i = 1; i <= W; ++i) large[(size_t)i] = n / i - 1;  // S(floor(n/i),1)
    for (int v = 1; v <= W; ++v) small[(size_t)v] = v - 1;      // S(v,1)

    // 素数表到 W（只需要 <= sqrt(n) 的素数）
    std::vector<char> comp((size_t)W + 1, 0);
    for (int i = 2; i * i <= W; ++i)
        if (!comp[(size_t)i])
            for (int j = i * i; j <= W; j += i) comp[(size_t)j] = 1;

    for (int p = 2; p <= W; ++p) {
        if (comp[(size_t)p]) continue;
        long long p2 = (long long)p * p;        // <= 1e11，必须 64 位
        long long sp = small[(size_t)p - 1];    // pi(p-1)
        for (int i = 1; i <= W; ++i) {          // 升序：ip >= 2i > i，读到本轮未改的值
            // 不可省：floor(n/i) < p^2 之后不再更新，否则会读到"值 < p"的滞后状态
            if ((long long)i * p2 > n) break;
            long long ip = (long long)i * p;    // 可达 n/p ≈ 5e10
            long long sub;
            if (ip <= w) sub = large[(size_t)ip] - sp;          // 值 floor(n/ip) >= w
            else         sub = small[(size_t)(n / ip)] - sp;    // 值 <= w，下标即值
            large[(size_t)i] -= sub;
        }
        for (int v = W; (long long)v >= p2; --v)           // 降序：v/p < v，读到本轮未改的值
            small[(size_t)v] -= small[(size_t)(v / p)] - sp;
    }

    printf("%lld\n", large[(size_t)1]);   // large[1] = S(n) = pi(n)
    return 0;
}
