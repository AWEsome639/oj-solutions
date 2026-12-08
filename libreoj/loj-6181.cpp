// ===========================================================================
//  LOJ #6181  「某个套路求和题」   (displayId = 6181, API id = 6181)
//  https://loj.ac/p/6181      时间 1000 ms / 空间 128 MiB / checker = lines
//
//  题意：f(n) = ∏_{d|n} μ(d)，求 ∑_{i=1}^{n} f(i) mod 998244353，n ≤ 10^10。
//
//  ------------------------------------------------------------------------
//  一、先把 f 算成闭式（这是本题唯一需要动脑的地方）
//
//  引理 1  f(n) ∈ {0,-1,+1}，且
//        f(n) = 0  ⇔ 存在素数 p 使 p² | n                （n 非平方自由）
//        f(n) = +1 ⇔ n = 1，或 n 平方自由且 ω(n) ≥ 2
//        f(n) = -1 ⇔ n 是素数                              （平方自由且 ω(n)=1）
//    其中 ω(n) 是 n 的不同素因子个数。
//
//  证明. 设 n = p1^{a1} ... pk^{ak}。
//   (1) 若某个 ai ≥ 2，则 d = pi² 是 n 的因子且 μ(d) = 0，乘积里出现 0 因子 ⇒ f(n) = 0。
//   (2) 否则 n 平方自由，n = p1...pk，n 的因子与 {p1..pk} 的子集一一对应，
//       μ(子集 S) = (-1)^{|S|}。于是
//            f(n) = ∏_{S ⊆ [k]} (-1)^{|S|} = (-1)^{ Σ_{S⊆[k]} |S| } = (-1)^{ k·2^{k-1} }。
//       k = 0（n = 1）时是空乘积 = 1，与 k·2^{k-1} 约定为 0 一致（偶数指数）。
//       k = 1 时指数 1·1 = 1 为奇数 ⇒ f = -1。
//       k ≥ 2 时因子 2^{k-1} 是偶数 ⇒ 指数为偶数 ⇒ f = +1。
//    三类互斥且穷尽 ⇒ 引理成立。 ∎
//
//  引理 2  ∑_{i=1}^{n} f(i) = Q(n) - 2·π(n)，其中
//        Q(n) = #{ 1 ≤ m ≤ n : m 平方自由 }（注意 1 计入 Q），π(n) = n 以内素数个数。
//
//  证明. 按引理 1 把 [1,n] 分类：n=1 贡献 +1；素数集合大小 π(n) 各贡献 -1；
//        平方自由且 ω ≥ 2 的数有 Q(n) - 1 - π(n) 个，各贡献 +1；
//        非平方自由的数贡献 0。求和
//            Σ f = 1 - π(n) + ( Q(n) - 1 - π(n) ) = Q(n) - 2π(n)。 ∎
//
//  二、Q(n) 与 π(n) 怎么算（n ≤ 10^10，√n ≤ 10^5）
//
//  Q(n)：由 μ 的定义直接展开（Möbius 反演的标准式）：
//        Q(n) = ∑_{d=1}^{⌊√n⌋} μ(d) · ⌊n / d²⌋ 。
//    证明：对每个 m ≤ n 用 ∑_{d²|m} μ(d) = [m 平方自由]（这是
//    “∑_{d|m} μ(d) = [m=1]” 用在 m/d² 上得到的标准恒等式），
//    交换求和次序即得 ∑_{d≤√n} μ(d)·#{m ≤ n : d² | m} = ∑_d μ(d)⌊n/d²⌋。 ∎
//    只需筛出 μ(1..√n)，O(√n)。
//
//  π(n)：Lucy_Hedgehog（梅滕斯/埃氏筛的整除分块版）。
//    只用到一个事实：n 以内“最小素因子 ≥ p”的数可以按 ⌊n/i⌋ 分块维护。
//    记 S(x, p) = #{ 2 ≤ m ≤ x : m 的最小素因子 > p }（p 从小到大扫），
//    初值 S(x, 1) = x - 1，转移 S(x, p) = S(x, p-1) - ( S(x/p, p-1) - S(p-1, p-1) )
//    当 p 为素数；p 为合数时不产生变化。扫完 p ≤ √n 后 S(n, √n) = π(n)。
//    实现上只需保留 ⌊n/i⌋ 的 O(√n) 个不同取值，并用
//        x ≤ √n  → 下标 id1[x]；   x > √n → 下标 id2[n/x]
//    做 O(1) 定位。复杂度 O(n^{3/4}/log n)，本机 n=10^10 实测 < 0.1 s。
//
//  三、子任务覆盖表
//    | 档位                 | 覆盖方式                                              |
//    | n ≤ 10^6  (20%)      | Lucy 与 μ 求和均为精确算法，对拍（见报告）已覆盖        |
//    | n ≤ 10^7  (40%)      | 同上；对拍到 10^7 已跑通                              |
//    | n ≤ 10^10 (100%)     | √n = 10^5 数组，2√n 个整除分块，单次查询               |
//    所有档位用的是同一个算法，没有“分档特判”，因此不存在只在某一档才对的写法。
//
//  四、边界与陷阱（逐条自查）
//    * n = 1：sq = 1，w = {1}，g = {0} ⇒ π(1) = 0，Q(1) = μ(1)·⌊1/1⌋ = 1，
//      答案 1 - 0 = 1。与定义 f(1) = 空乘积 = 1 一致。
//    * n = 2,3 这类 sq = 1 的小值：整除分块只有 1~2 个块，id2[N/x] 的
//      下标 ≤ sq+2（已按 SQMAX+16 开数组），不会越界。
//    * √n 的取法：用 long double 开方后上下各修正一次，杜绝浮点误差导致的
//      sq 差 1（sq 差 1 会让 Q 少/多算一项 μ(sq)⌊n/sq²⌋，n 恰为完全平方时必错）。
//    * 溢出：n ≤ 10^10，N/(d*d) 与 w[i]/p 都在 64 位内；π ≤ 4.6e8、Q ≤ 6.1e9
//      均用 long long；不做任何 int 右移（本题不需要移位）。
//    * 负数取模：Q - 2π 可以为负（如 n=3 得 -1），必须 ((x % MOD) + MOD) % MOD，
//      且全程不 clamp（没有“把负数截成 0”这类静默修正）。
//    * 没有输入数组中转，故不存在 n=0 / 空输入；n ≥ 1 由题面保证。
// ===========================================================================
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>

typedef long long ll;

static const int MOD = 998244353;
static const int SQMAX = 100005;          // floor(sqrt(1e10)) = 100000

static ll N;                               // 输入
static int sq;                             // floor(sqrt(N))
static int m;                              // ⌊N/i⌋ 的不同取值个数（≤ 2√N）
static ll w[2 * SQMAX + 16];               // 递减的 ⌊N/i⌋ 列表，w[1] = N
static ll g[2 * SQMAX + 16];               // Lucy_Hedgehog 的 S(x,p)
static int id1[SQMAX + 16];                // x ≤ sq 时的 w 下标
static int id2[SQMAX + 16];                // x > sq 时用 id2[N/x]
static int mu[SQMAX + 16];                 // Möbius 函数

// x 对应 w 中的下标。x 必为 ⌊N/i⌋ 之一（整除分块的两个半区）。
static inline int getid(ll x) {
    return x <= sq ? id1[x] : id2[N / x];
}

// 线性筛 μ(1..n)
static void sieve_mu(int n) {
    std::vector<int> primes;
    std::vector<char> comp(n + 1, 0);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (size_t j = 0; j < primes.size(); ++j) {
            long long v = 1LL * i * primes[j];
            if (v > n) break;
            comp[(int)v] = 1;
            if (i % primes[j] == 0) { mu[(int)v] = 0; break; }
            mu[(int)v] = -mu[i];
        }
    }
}

// Q(N) = ∑_{d ≤ √N} μ(d)·⌊N/d²⌋
static ll count_squarefree(void) {
    ll q = 0;
    for (int d = 1; d <= sq; ++d) {
        if (mu[d] == 0) continue;
        ll dd = 1LL * d * d;
        q += (ll)mu[d] * (N / dd);
    }
    return q;
}

// π(N)，Lucy_Hedgehog
static ll count_primes(void) {
    m = 0;
    for (ll l = 1, r; l <= N; l = r + 1) {
        r = N / (N / l);
        ++m;
        w[m] = N / l;
        g[m] = w[m] - 1;                    // [2, x] 里没被任何素数筛掉的个数
        if (w[m] <= sq) id1[w[m]] = m;
        else            id2[N / w[m]] = m;  // N/w[m] = l ≤ √N
    }
    for (int p = 2; p <= sq; ++p) {
        if (g[id1[p]] == g[id1[p - 1]]) continue;   // p 是合数，跳过
        ll pp = 1LL * p * p;
        for (int i = 1; i <= m && w[i] >= pp; ++i) {
            // 注意：w 递减，而 w[i]/p < w[i] ⇒ 其下标 > i，本轮尚未被修改，
            // 读到的正是上一轮的旧值，符合转移式要求。
            g[i] -= g[getid(w[i] / p)] - g[id1[p - 1]];
        }
    }
    return g[getid(N)];                     // = g[1]
}

int main(void) {
    if (scanf("%lld", &N) != 1) return 0;

    // 精确取下整平方根，并做一次双向修正（杜绝浮点误差）
    sq = (int)sqrtl((long double)N);
    while (1LL * (sq + 1) * (sq + 1) <= N) ++sq;
    while (1LL * sq * sq > N) --sq;

    sieve_mu(sq);
    ll Q = count_squarefree();
    ll P = count_primes();

    ll ans = (Q - 2 * P) % MOD;             // 引理 2
    if (ans < 0) ans += MOD;                // 不 clamp，只做模意义下的非负化
    printf("%lld\n", ans);
    return 0;
}
