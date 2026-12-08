// LibreOJ #6077 「2017 山东一轮集训 Day7」逆序对
// ------------------------------------------------------------------
// 题意：统计长度为 n、逆序对数恰为 k 的排列个数，mod 1e9+7。
//
// 一、Lehmer 码
//   排列 <-> 逆序序列 (c_1,...,c_n)，0 <= c_i <= i-1，且 sum c_i = inv。
//   故答案 A(n,k) = [x^k] prod_{i=1..n} (1+x+...+x^{i-1})
//                = [x^k] prod_{i=1..n} (1-x^i) / (1-x)^n .
//
// 二、分子：分拆成互异部分
//   P_n(x) = prod_{i=1..n}(1-x^i) = sum_{m>=0} (-1)^m x^{m(m+1)/2} * [n choose m]_x
//   其中 [n choose m]_x 为 Gauss 二项式（系数 = 装进 m x (n-m) 盒子的分拆数）。
//   证明（双射，非引用）：把 n 以内、恰 m 个互异部分 lambda_1>...>lambda_m>=1
//   映射为 mu_i = lambda_i - (m-i+1)，则 mu 非增、0 <= mu_i <= n-m，和减少
//   m(m+1)/2；反向 lambda_i = mu_i + (m-i+1) 严格递增，是双射。符号 (-1)^m 精确
//   对应"取 m 个因子 (1-x^i)"的符号，故恒等式对每个次数逐项成立。
//
//   Gauss 二项式的相邻递推（m -> m+1）：
//     [n choose m+1]_x = [n choose m]_x * (1 - x^{n-m}) / (1 - x^{m+1})
//   => 逐次做 O(k) 的"乘 (1-x^d)"与"除 (1-x^m)"（后者用 g[j] = h[j] + g[j-m]），
//   只需算到次数 need_m = k - m(m+1)/2。m 上限 M 满足 m(m+1)/2 <= k，M ~ sqrt(2k)。
//   复杂度 O(k*sqrt(k))。
//
// 三、卷上 (1-x)^{-n}
//   (1-x)^{-n} = sum_{t>=0} C(n+t-1, t) x^t
//   => 答案 = sum_{j=0..k} f_j * C(n+k-j-1, k-j)，f_j = [x^j] P_n(x)。
//   C 的上标 n+k-1 <= 2e5，预处理阶乘/逆阶乘即可。
//
// 边界：k > n(n-1)/2 答案 0；k=0 答案 1；n=1 时对 k>=1 答案 0（公式自动给出）。
// 全程 long long 乘法，无移位运算。
// ------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

static long long mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n = 0, k = 0;
    if (!(cin >> n >> k)) return 0;

    // 端点 1：k 非法或超过最大逆序对数 C(n,2)
    if (k < 0) { cout << 0 << "\n"; return 0; }
    long long maxInv = (long long)n * (n - 1) / 2;
    if ((long long)k > maxInv) { cout << 0 << "\n"; return 0; }

    // 阶乘预处理，上标最大 n + k - 1 <= 2e5
    int N = n + k;
    vector<long long> fact(N + 1), ifact(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * (long long)i % MOD;
    ifact[N] = mod_pow(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) ifact[i - 1] = ifact[i] * (long long)i % MOD;

    // f[j] = [x^j] prod_{i=1..n}(1-x^i)，只需 0..k
    vector<int> f(k + 1, 0), a(k + 1, 0), b(k + 1, 0);
    f[0] = 1;  // m = 0 项
    a[0] = 1;  // a = [n choose 0]_x = 1

    // M = max{ m : m(m+1)/2 <= k }，并保证 m <= n
    long long M = (long long)((sqrt((double)8.0 * k + 1.0) - 1.0) / 2.0);
    while (M > 0 && M * (M + 1) / 2 > k) M--;
    while ((M + 1) * (M + 2) / 2 <= k) M++;
    if (M > n) M = n;

    for (long long m = 1; m <= M; m++) {
        long long shift = m * (m + 1) / 2;
        int need = k - (int)shift;      // 只需算到该次数
        int d = n - (int)m + 1;         // >= 1，因为 m <= n
        // b = a * (1 - x^d) / (1 - x^m)，截断到 need
        for (int j = 0; j <= need; j++) {
            int x = a[j];
            if (j >= d) { x -= a[j - d]; if (x < 0) x += (int)MOD; }
            if (j >= (int)m) { x += b[j - (int)m]; if (x >= (int)MOD) x -= (int)MOD; }
            b[j] = x;
        }
        // 累加 (-1)^m * x^shift * b
        if (m & 1) {
            for (int j = 0; j <= need; j++) {
                int v = f[j + (int)shift] - b[j];
                if (v < 0) v += (int)MOD;
                f[j + (int)shift] = v;
            }
        } else {
            for (int j = 0; j <= need; j++) {
                int v = f[j + (int)shift] + b[j];
                if (v >= (int)MOD) v -= (int)MOD;
                f[j + (int)shift] = v;
            }
        }
        a.swap(b);  // a 现在是 [n choose m]_x（0..need 有效）
    }

    long long ans = 0;
    for (int j = 0; j <= k; j++) {
        if (f[j] == 0) continue;
        // C(n + k - j - 1, k - j)
        int top = n + k - j - 1, bot = k - j;
        long long binom = fact[top] * ifact[bot] % MOD * ifact[top - bot] % MOD;
        ans += (long long)f[j] * binom % MOD;
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans % MOD << "\n";
    return 0;
}
