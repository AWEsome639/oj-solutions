// LibreOJ #6389  「THUPC 2018」好图计数 / Count
//
// 结论：题面里归纳定义的“好的图”恰是 cograph（不含诱导 P4 的图）。
//   记 GOOD 为最小闭包，COG 为 cograph 类。
//   · 由规则 2、3：G_i 好 ⇒ 把它们的补图取并再取补 = join 好 ⇒ GOOD 对不交并、join 封闭，
//     故 GOOD ⊇ COG（cograph 就是 K1 经不交并/join 生成的类）。
//   · cograph 类本身对补封闭（诱导 P4 取补仍是诱导 P4），也对不交并封闭 ⇒ 满足三条规则
//     ⇒ COG ⊇ GOOD。于是 GOOD = COG。
//
// 计数：设 a_n = n 点好的图数（a_0 = 1），s_n = n 点连通的好的图数。
//   n ≥ 2 时「连通 ↔ 余图不连通」在 cograph 上成立（连通 cograph 的余图分解为 ≥2 块），
//   补图是连通/不连通之间的双射 ⇒ s_n = a_n - s_n ⇒ s_n = a_n / 2。
//   （n = 1 例外：s_1 = a_1 = 1。）
//   由 s_n = a_n/2 立得 a_n 恒为偶数（n ≥ 2），与 a_2 = 2, a_3 = 4, a_4 = 10 … 一致。
//
// 生成函数：连通块是无标号多重集，Euler 变换
//   A(x) = ∏_{m≥1} (1 - x^m)^{-s_m},   A(x) = Σ a_n x^n.
//   取对数求导：x A'(x) = A(x) Σ_k b_k x^k，b_k = Σ_{d|k} d·s_d，比较系数
//   n·a_n = Σ_{k=1}^{n} b_k a_{n-k}   (a_0 = 1).
//   把 b_n = n·s_n + R_n 拆出来，R_n = Σ_{d|n, d<n} d·s_d（真因子部分），再用 s_n = a_n/2：
//   n·a_n = S_n + n·a_n/2 + R_n  ⇒  a_n = 2(S_n + R_n)/n,  S_n = Σ_{k=1}^{n-1} b_k a_{n-k}.
//   n ≤ 23333 < P（2^29 < P < 2^30）⇒ n、2 在 mod P 下均可逆，除法合法。
//
// 复杂度 O(N^2 + N log N)，N = max n ≤ 23333（Σ(n-1) ≈ 2.7e8 次乘加）。

#include <bits/stdc++.h>
#include <cstdio>
#include <cstdlib>
#include <vector>

typedef long long ll;
typedef unsigned long long ull;

int main() {
    int T = 0;
    if (scanf("%d", &T) != 1) return 0;
    int P = 0;
    if (scanf("%d", &P) != 1) return 0;
    if (T <= 0) return 0;

    std::vector<int> q((size_t)T, 1);
    int N = 0;
    for (int i = 0; i < T; i++) {
        if (scanf("%d", &q[(size_t)i]) != 1) q[(size_t)i] = 1;
        if (q[(size_t)i] > N) N = q[(size_t)i];
    }

    std::vector<int> a((size_t)N + 1, 0);   // a[n] = n 点好的图数
    std::vector<int> B((size_t)N + 1, 0);   // B[n] = Σ_{d|n, d<n} d*s_d （真因子部分）
    std::vector<int> b((size_t)N + 1, 0);   // b[n] = Σ_{d|n} d*s_d
    std::vector<int> inv((size_t)N + 2, 0); // inv[n] = n^{-1} mod P

    a[0] = 1 % P;                           // 空图
    if (N >= 1) {
        a[1] = 1 % P;                       // 单点，基础情形
        b[1] = a[1];                        // b_1 = 1*s_1 = 1
        for (int m = 2; m <= N; m++) {      // 把 d=1 的贡献派给所有倍数
            int t = B[m] + a[1];
            if (t >= P) t -= P;
            B[m] = t;
        }
    }
    if (N >= 2) {
        inv[1] = 1 % P;                     // 线性递推求逆元（P 为质数且 i ≤ N < P）
        for (int i = 2; i <= N; i++)
            inv[i] = (int)((ull)(P - P / i) * (ull)inv[P % i] % (ull)P);
    }
    const int inv2 = (int)(((ull)P + 1) >> 1);  // P 为奇质数，(P+1)/2 = 2^{-1} mod P

    for (int n = 2; n <= N; n++) {
        // S_n = Σ_{k=1}^{n-1} b_k * a_{n-k}  （分块累加，避免每次取模）
        ull acc = 0;
        for (int k = 1; k < n; k++) {
            acc += (ull)b[(size_t)k] * (ull)a[(size_t)(n - k)];
            if (acc >= (1ULL << 63)) acc %= (ull)P;
        }
        int S = (int)(acc % (ull)P);
        int R = B[(size_t)n];               // 真因子部分
        int sum = S + R;
        if (sum >= P) sum -= P;
        a[(size_t)n] = (int)((ull)2 * (ull)sum % (ull)P * (ull)inv[(size_t)n] % (ull)P);
        int s = (int)((ull)a[(size_t)n] * (ull)inv2 % (ull)P);        // s_n = a_n/2
        int ns = (int)((ull)n * (ull)s % (ull)P);
        int bb = B[(size_t)n] + ns;
        if (bb >= P) bb -= P;
        b[(size_t)n] = bb;                  // b_n = R_n + n*s_n
        for (int m = n + n; m <= N; m += n) {   // 把 d=n 的贡献派给所有倍数
            int t = B[(size_t)m] + ns;
            if (t >= P) t -= P;
            B[(size_t)m] = t;
        }
    }

    for (int i = 0; i < T; i++) printf("%d\n", a[(size_t)q[(size_t)i]]);
    return 0;
}
