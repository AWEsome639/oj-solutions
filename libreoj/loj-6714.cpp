// LibreOJ #6714 「Stupid Product」
// 题目页 https://loj.ac/p/6714    |    模数 998244353    |    n <= 10^10
//
// 题意：f(x) = 权值（各项乘积）恰为 x 的序列个数，序列各项 a_i > 1，空序列权值 1（故 f(1)=1）。
//       求 S(n) = Σ_{i=1..n} f(i) mod 998244353。
//
// ============================ 推导（自己证的，不抄题解） ============================
// 记 S(N) = Σ_{i=1..N} f(i)。按定义 S(N) 就是「乘积不超过 N 的序列条数」（f 精确按权值计数）。
//
// 核心递推：S(N) = 1 + Σ_{d=2..N} S(⌊N/d⌋)。
//   证：任取一条乘积 ≤ N 的序列。若为空序列，恰 1 条。否则首项 a_1 = d ≥ 2；固定 d 后，剩下的尾巴
//   （允许为空，即长度为 1 的序列到此为止）是一列元素均 ≥ 2 的序列，乘积 p 满足 d·p ≤ N，
//   即 p ≤ ⌊N/d⌋，这样的尾巴条数恰为 S(⌊N/d⌋)。按首项 d 分类，不同 d 得不同序列（首项不同），
//   无重无漏，故求和即得。空序列单列成 "1"。
//
// 等价推导（卷积，互相校验）：剥离首项得 f(x) = Σ_{d|x, d<x} f(d)（f(1)=1）。令 g(1)=1, g(n)=-1 (n≥2)，
//   则 (f*g)(n) = Σ_{d|n} g(d)·f(n/d) = f(n) - Σ_{e|n, e<n} f(e)，n≥2 时为 0、n=1 时为 1，即 f*g = ε。
//   对 n ≤ N 求和：1 = Σ_{n≤N}(f*g)(n) = Σ_{d≤N} g(d)·S(⌊N/d⌋) = S(N) - Σ_{d=2..N} S(⌊N/d⌋)。
//   即 S(N) = 1 + Σ_{d=2..N} S(⌊N/d⌋)，与上面的组合证明一致（也等价于 Dirichlet 级数 F(s)=1/(2-ζ(s))）。
//
// 注意 f 不是积性函数：f(6)=3 而 f(2)f(3)=1 ⇒ 不能用线性筛。小值 f 用递推本身算：
//   f[1]=1；对 i 升序，轮到 i 时 f[i] 已等于 Σ_{d|i, d<i} f[d]（每个真因子 d<i 在它自己的回合已把 f[d]
//   撒给倍数 i），再把 f[i] 撒给 2i, 3i, …, ≤ T。归并代价 Σ_{i≤T} T/i = O(T log T)。
//
// 杜教筛：上式正是杜教筛的标准形式。按 ⌊N/d⌋ 分块（块内值相同），块数 O(√N)；边界值 v ≤ T 查前缀表，
//   v > T 记忆化递归。递归宗量 ⌊N/d⌋ < N（d ≥ 2, N ≥ 2）严格变小，递归深度 O(log N)，终止。
//   取 T = ⌊N^{2/3}⌋ + 4：时间 O(N^{2/3})，空间 O(T) = O(N^{2/3})。
//   N=10^10 时 T ≈ 4.64e6 ⇒ int 数组约 19 MB，时间 ≈ 1e7~2e7 次运算。
//
// 端点自检（闭合公式验端点）：N=1 ⇒ S=1（只有空序列）✓；N=2 ⇒ 1+S(1)=2=f(1)+f(2) ✓；
//   N=10 ⇒ 19（与样例 1 一致）✓；分块从 l=2 开始，故递推里不会出现自引用 S(N)。
//
// 溢出与 UB：cnt=(r-l+1) 先 % MOD 再乘，两个 <MOD 的 int 乘积 < 1e18 < 9.22e18 (long long) ✓；
//   撒点 f[j]+f[i] < 2·MOD < 2^31，每次加完立即取模 ✓；无任何位移运算（不存在 int>>b 的 UB）；
//   n、⌊N/d⌋、块长 r-l+1 一律 long long。无 clamp：所有答案原样输出。
// ================================================================================

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

static int gT = 0;                              // 预计算阈值 T
static vector<int> pref;                        // pref[i] = S(i)（i <= gT），原地变成前缀和
static unordered_map<long long, int> memo;      // 杜教筛记忆化：v(>T) -> S(v)

// 预计算 f[1..T] 并转成前缀和 S[0..T]。
// 不变式：进入 i 的回合时 pref[i] = Σ_{d|i, d<i} f(d) = f(i)（i>1），pref[1]=1。
static void build(int T) {
    gT = T;
    pref.assign((size_t)T + 1, 0);
    if (T >= 1) pref[1] = 1;
    for (int i = 1; i <= T; ++i) {
        const int fi = pref[i];                 // 此时 f(i) 已定，撒给倍数（只撒给 > i 的倍数）
        for (int j = i + i; j <= T; j += i) {
            int v = pref[j] + fi;
            if (v >= MOD) v -= MOD;             // 两个 <MOD 相加 < 2^31，安全
            pref[j] = v;
        }
    }
    for (int i = 1; i <= T; ++i) {              // 原地转前缀和（之后不再需要裸 f）
        int v = pref[i] + pref[i - 1];
        if (v >= MOD) v -= MOD;
        pref[i] = v;
    }
}

// 杜教筛：S(n) = 1 + Σ_{d=2..n} S(⌊n/d⌋)，按 ⌊n/d⌋ 分块
static int dujiao(long long n) {
    if (n <= (long long)gT) return pref[(size_t)n];
    unordered_map<long long, int>::iterator it = memo.find(n);
    if (it != memo.end()) return it->second;
    long long res = 1;                          // 空序列这一条
    for (long long l = 2, r; l <= n; l = r + 1) {
        long long q = n / l;                    // 块内 ⌊n/d⌋ 恒为 q
        r = n / q;                              // 块的右端点（q>=1 故 r 有定义）
        long long cnt = (r - l + 1) % MOD;      // 先取模，避免 1e10 × 1e9 溢出
        res += cnt * (long long)dujiao(q) % MOD;
        if (res >= MOD) res -= MOD;             // res < MOD，加项 < MOD ⇒ 和 < 2^31
    }
    int val = (int)res;
    memo[n] = val;
    return val;
}

// 阈值 T：取 ⌊n^{2/3}⌋ + 4（+4 抵消 double 的 pow 误差），并保证 1 ≤ T ≤ n。
// 这里是参数选择，不是「静默 clamp」：n 由题目保证 ≥ 1；T = n 时整个前缀表覆盖 1..n，递推自然走查表分支。
static int pickT(long long n) {
    if (n <= 1) return (int)n;
    long long t = (long long)floor(pow((double)n, 2.0 / 3.0)) + 4;
    if (t < 1) t = 1;
    if (t > n) t = n;
    return (int)t;
}

static int solve(long long n) {
    if (n <= 0) return 0;                       // 题目保证 n ≥ 1，此处仅为越界防御
    build(pickT(n));
    memo.clear();
    memo.reserve(1 << 16);
    return dujiao(n);
}

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    printf("%d\n", solve(n));
    return 0;
}
