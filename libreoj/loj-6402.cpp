// LibreOJ #6402  「yww 与校门外的树」
// 验收对象：api.loj.ac getProblem id=6402，title = yww 与校门外的树
// 标签：NTT / 生成函数 / 组合计数
//
// ============================ 一、题意化简（自己推） ============================
// n 棵树高度 a_i 是 [0,1] 均匀随机实数。i<j 且 a_i<a_j 时连一条无向边。
//
// 关键 1（猴子行为）：绳索是固定的，一个连通块（component）被某只猴子选中后，
//   块内所有苹果一次性被摘光；之后任何猴子再到这个块都摘到 0 个，按题意「离开
//   猴群、不影响团结度」。所以团结度 = ∏_{C 是连通块} |C|，与猴子顺序、猴子总数
//   都无关（题面说 n 只 / 2n 只 / ∞ 只，正是暗示这点）。
//
// 关键 2（随机性）：高度独立连续随机 ⇒ 几乎必然两两不同，于是图只依赖相对大小，
//   n 棵树的 n! 种相对顺序等概率（各 1/n!）。故
//       ans = s·n! = Σ_{π∈S_n} ∏_{C∈comp(G(π))} |C| ，
//   其中 G(π) 的边为 i<j 且 π_i<π_j（π 是高度的排名）。
//   样例 1 核对：π=12 一块大小 2 贡献 2；π=21 两块各 1 贡献 1；2+1=3 ✓
//
// ============================ 二、连通块结构 ============================
// 记前缀集合 P_m={a_1..a_m}。割裂点 m 处没有任何越过的边
//   ⟺ ∀ i≤m<j : a_i > a_j
//   ⟺ P_m 恰好是全体中最高的 m 个值（即 P_m = {n-m+1,...,n} 的位次集）。
// 于是：连通块 ⟺ 用这些「割裂点」把位置切成的极大段。
//   位置 m 是割裂点 ⇔ 前 m 个元素恰为 top-m 集合。
// 块内没有割裂点 ⇒ 块内连通（否则块内某component的结尾就是全图割裂点，因为块
// 的值是连续区间且整体比后面所有值大）。
//
// 推论：任一排列有唯一的「块分解」，从左到右第 t 块取一段连续值区间，且这些
// 值区间随 t 递减（第一块拿最大的那 L_1 个值……）。看清：块大小 L_1..L_k 一旦
// 给定，各块的值集合被强制确定，块间无额外自由度。
//
// ============================ 三、生成函数 ============================
// 令 f(L) = 长度 L 的排列中「无内部割裂点」的个数（即单块/连通数）。
// 由唯一的块分解（相当于 SEQ 构造）：
//     G(x) = Σ_{L≥0} L! x^L = 1 / (1 - Σ_{L≥1} f(L) x^L) = 1/(1 - F0(x))
//   ⇒ F0(x) = 1 - 1/G(x)。
// 答案带权 ∏|C|：块权为 f(L)·L，故
//     S(x) = Σ_{n≥0} ans_n x^n = 1 / (1 - Σ_{L≥1} f(L)·L·x^L) = 1/(1 - x·F0'(x))。
// 所以只需两次幂级数求逆（998244353 上 NTT，O(n log n)）。
//
// 端点/闭合公式自检（手算，已与暴力核对）：
//   G = 1 + x + 2x² + 6x³ + ...，1/G = 1 - x - x² - 3x³ - ...
//   ⇒ F0 = x + x² + 3x³ + ...（f(1)=1, f(2)=1, f(3)=3，与枚举一致）
//   ⇒ F = x·F0' = x + 2x² + 9x³ + ...
//   ⇒ S = 1/(1 - x - 2x² - 9x³ - ...) = 1 + x + 3x² + 14x³ + ...
//     即 ans_1=1, ans_2=3, ans_3=14（n=3 六排列贡献 3+3+3+2+2+1=14 ✓）
//
// ============================ 四、子任务覆盖表 ============================
// 子任务 1  n ≤ 10     10 分：本解法直接输出（O(n log n)）✓
// 子任务 2  n ≤ 100    10 分：✓
// 子任务 3  n ≤ 5000   20 分：✓
// 子任务 4  n ≤ 1e5    40 分：✓
// 子任务 5  n ≤ 2e5    10 分：✓
// 子任务 6  n ≤ 5e5    10 分：✓（NTT 长度 ≤ 2^20，双求逆，实测 ~0.4s）
// 所有子任务用同一算法；无特判/无分段，只有 n 规模变大时 NTT 长度变长。
//
// 复杂度：时间 O(n log n)，空间 O(n)。无精度问题（全程整数取模）。
// 无静默 clamp：只做「截断到所需长度」的标准 resize（见 poly_inverse 注释）。
// ============================================================================

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;   // 题面给定的模数
static const int PRIMITIVE_ROOT = 3; // 998244353 = 119 * 2^23 + 1，原根 3

static inline int mod_pow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// ------------------------------ NTT 实现 ------------------------------
namespace ntt_impl {

int max_log = 0;
vector<int> offs;    // offs[lev] = 第 lev 层单位根表在 roots/iroots 中的起点
vector<int> roots;   // 第 lev 层：w_len^j, j < len/2, len = 2^lev
vector<int> iroots;  // 其逆
bool inited = false;

// 预处理所有层单位根；n 必须是 2 的幂，且后续变换长度不超过 n
void init(int n) {
    int lg = 0;
    while ((1 << lg) < n) ++lg;   // lg <= 21，1<<lg 不会溢出 int
    if (inited && lg <= max_log) return;
    max_log = lg;
    offs.assign(lg + 1, 0);
    int total = 0;
    for (int lev = 1; lev <= lg; ++lev) {
        offs[lev] = total;
        total += (1 << (lev - 1));
    }
    roots.assign(total, 0);
    iroots.assign(total, 0);
    for (int lev = 1; lev <= lg; ++lev) {
        int len = 1 << lev;
        int w = mod_pow(PRIMITIVE_ROOT, (MOD - 1) / len);
        int iw = mod_pow(w, MOD - 2);
        long long cur = 1, icur = 1;
        const int half = len >> 1;
        for (int j = 0; j < half; ++j) {
            roots[offs[lev] + j] = (int)cur;
            iroots[offs[lev] + j] = (int)icur;
            cur = cur * w % MOD;
            icur = icur * iw % MOD;
        }
    }
    inited = true;
}

// 原地 NTT。a.size() 必须是 2 的幂；inverse 时最后除 n。
void transform(vector<int>& a, bool inverse) {
    const int n = (int)a.size();
    if (n <= 1) return;
    int lg = 0;
    while ((1 << lg) < n) ++lg;
    // 位逆序置换
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int lev = 1; lev <= lg; ++lev) {
        const int len = 1 << lev;
        const int half = len >> 1;
        const int* w = (inverse ? iroots.data() : roots.data()) + offs[lev];
        for (int i = 0; i < n; i += len) {
            int* p = a.data() + i;
            for (int j = 0; j < half; ++j) {
                const int u = p[j];
                const int v = (int)((long long)p[j + half] * w[j] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                p[j] = x;
                p[j + half] = y;
            }
        }
    }
    if (inverse) {
        const long long ninv = mod_pow(n, MOD - 2);
        for (int& x : a) x = (int)(x * ninv % MOD);
    }
}

} // namespace ntt_impl

// ------------------------ 幂级数求逆（Newton 迭代） ------------------------
// 返回 b，满足 a·b ≡ 1 (mod x^len)，且 b.size() == len。要求 a[0] != 0。
//
// 迭代：已知 b 在 mod x^m 下正确，令 sz=2m。
//   e = a·b - 1，则 e ≡ 0 (mod x^m)；b_new = b - b·e（mod x^sz）。
// 卷积用长度 sz 的循环卷积（NTT 长度 sz）：a 截到 sz，b 次数 < m。
// 精确积的次数 ≤ (sz-1)+(m-1) = 3m-2，循环折叠只把次数 ≥2m 的项折进 <m-2，
// 恰好落在我们丢弃的低半段；高半段 [m, 2m) 仍是精确值。第二次同理。
// 因此低半段 b 直接沿用，高半段取 b_new[i] = -（b·e 的系数 i）。
// 注意：resize 只是「只保留所需前 len 项」的截断，不是对数值做 clamp。
vector<int> poly_inverse(const vector<int>& a, int len) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < len) {
        const int sz = m << 1;
        vector<int> f(sz, 0), g(sz, 0);
        const int lim = (int)a.size() < sz ? (int)a.size() : sz;
        for (int i = 0; i < lim; ++i) f[i] = a[i];
        for (int i = 0; i < m; ++i) g[i] = b[i];

        ntt_impl::transform(f, false);
        ntt_impl::transform(g, false);
        for (int i = 0; i < sz; ++i) f[i] = (int)((long long)f[i] * g[i] % MOD);
        ntt_impl::transform(f, true);          // f = a·b 循环卷积
        for (int i = 0; i < m; ++i) f[i] = 0;  // 丢弃被折叠污染的低半段
        ntt_impl::transform(f, false);
        for (int i = 0; i < sz; ++i) f[i] = (int)((long long)f[i] * g[i] % MOD);
        ntt_impl::transform(f, true);          // 高半段 = (b·e) 精确系数

        const int newlen = sz < len ? sz : len;
        b.resize(newlen);
        for (int i = m; i < newlen; ++i) b[i] = f[i] ? MOD - f[i] : 0;
        m = sz;
    }
    return b;
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { puts("0"); return 0; }   // 题面保证 n>=1；防御性分支

    const int N = n + 1;                   // 需要 0..n 共 N 项

    // ---- 阶乘与 G(x) = Σ L! x^L ----
    vector<int> fact(N);
    fact[0] = 1;
    for (int i = 1; i < N; ++i) fact[i] = (int)((long long)fact[i - 1] * i % MOD);

    // 最大变换长度：Newton 迭代里 sz = 2m，m < N ⇒ sz < 2N
    int maxlen = 1;
    while (maxlen < (N << 1)) maxlen <<= 1;
    ntt_impl::init(maxlen);

    // ---- H = 1/G，F0 = 1 - H，F = x·F0'，P = 1 - F，S = 1/P ----
    vector<int> H = poly_inverse(fact, N);      // H[i] = [x^i] 1/G
    vector<int> F(N, 0);
    for (int i = 1; i < N; ++i) {               // F0[0]=1-H[0]=0，无需处理
        const int f0 = H[i] ? MOD - H[i] : 0;   // F0[i] = -H[i]
        F[i] = (int)((long long)i * f0 % MOD);  // x·F0' 取系数：i·F0[i]
    }
    vector<int> P(N, 0);
    P[0] = 1;                                   // 1 - F，F[0]=0
    for (int i = 1; i < N; ++i) P[i] = F[i] ? MOD - F[i] : 0;

    vector<int> S = poly_inverse(P, N);         // S = 1/(1-F)
    printf("%d\n", S[n]);
    return 0;
}
