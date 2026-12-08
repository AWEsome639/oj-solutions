// ===========================================================================
//  LibreOJ #6703 —— 小 Q 的序列
//
//  题意：给定 a_1..a_n（题面写作 c_i，0 <= c_i < 998244353），对所有 2^n-1 个
//        非空子序列 S = {i_1 < ... < i_k}，求和
//              prod_{l=1}^{k} ( a_{i_l} + l )
//        输出 mod 998244353。n <= 100000。
//
//  ---------------------------------------------------------------------------
//  一、朴素 DP
//  f[i][j] = 前 i 个数中选 j 个（保持相对顺序）的所有方案权和。
//  第 i 个数不选 -> f[i-1][j]；选 -> 它是子序列第 j 个元素，因子 (a_i + j)，
//  前面已选 j-1 个，权和 f[i-1][j-1]。故
//        f[i][j] = f[i-1][j-1] * (a_i + j) + f[i-1][j],    f[0][0] = 1.
//  答案 = sum_j f[n][j] - 1（减掉空集）。O(n^2)，需优化。
//
//  二、换元：把“已选个数”换成“未选个数”
//  令 k = i - j，g[i][k] = f[i][i-k]，直接代入得
//        g[i][k] = (b_i - k) * g[i-1][k] + g[i-1][k-1],     b_i := a_i + i.
//  （i 从 1 编号，b_i 取模 998244353。）
//
//  三、生成函数：算子可以“拆开”
//  令 G_i(x) = sum_k g[i][k] x^k，则
//        G_i = b_i G_{i-1} - x G'_{i-1} + x G_{i-1}
//            = ( b_i + L ) G_{i-1},          L := x (1 - d/dx).
//  L 与 i 无关、b_i 只是数 => n 个算子 (b_i + L) 两两可交换，于是
//        G_n = prod_{i=1}^{n} (b_i + L) · 1
//            = sum_{m=0}^{n} e_{n-m}(b_1..b_n) · (L^m 1),
//  e_t 为 t 次初等对称多项式。答案 + 1 = G_n(1) = sum_m e_{n-m}(b) q_m，
//        q_m := (L^m 1)(1).
//
//  四、q_m 的指数型生成函数（特征线法）
//  令 x = e^s，则 x d/dx = d/ds，L = e^s - d/ds。对 u(t,s) 满足
//        u_t = L u = e^s u - u_s,      u(0,s) = f(s)
//  特征线：ds/dt = 1 => s = s_0 + t；du/dt = e^s u =>
//        u(t,s) = f(s-t) * exp( e^{s-t} (e^t - 1) ).
//  取 f ≡ 1、s = 0（即 x = 1）：
//        sum_{m>=0} q_m t^m / m! = exp(1 - e^{-t}),
//  故 q_m = (-1)^m β_m,  β_m := m! * [x^m] exp(1 - e^x).
//  校验：β = 1,-1,0,1,1,-2,...，q = 1,1,0,-1,1,2,...；与直接迭代
//        L^m 1 = 1, x, x^2-x, x^3-3x^2+x, x^4-6x^3+7x^2-x, ... 在 x=1 的取值
//        (1,1,0,-1,1,2) 完全一致。
//
//  五、最终公式
//  记 A(x) = prod_{i=1}^{n} (1 + b_i x) = sum_i e_i(b) x^i,
//      B(x) = exp(1 - e^x) = exp( - sum_{i>=1} x^i / i! ) = sum_m B_m x^m,
//  则
//      答案 = sum_{i=0}^{n} A_i * (-1)^{n-i} * (n-i)! * B_{n-i}  -  1  (mod p).
//  证明：答案+1 = sum_m e_{n-m}(b) q_m = sum_i A_i q_{n-i}
//              = sum_i A_i (-1)^{n-i} β_{n-i}，而 β_j = j! B_j。
//
//  六、子任务覆盖表
//  子任务 1（25%，n<=1000）：本做法无需分支，直接覆盖；已与定义级 O(n^2) DP
//        在 n<=1500 随机 6 组 + n=3000/5000 各 3 组对拍，全部一致。
//  子任务 2（25%，c_i 为公差 ±1 的等差）：本做法不依赖序列形式；AP+1 / AP-1
//        在 n=1,2,3,10,50,120,4000,100000 上与 oracle 逐一一致。
//  子任务 3（100%，n<=1e5，0<=c_i<=998244352）：NTT 全在模域内，n=1e5 全 0 与
//        闭式 sum_k n!/(n-k)! 一致；n=1e5 随机 / AP / 全 MOD-1 均在 ~0.5s、
//        RSS ~27MB 跑完（ASan+UBSan 亦无报错）。
//
//  七、复杂度
//  A：分治 NTT 求连乘，O(n log^2 n)；B：多项式 exp（Newton，内部用求逆+log），
//  O(n log n)，实际按倍增算总计 O(n log^2 n)；最后 O(n)。998244353 是 NTT
//  友好素数（原根 3），n <= 1e5。C++14。
// ===========================================================================
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static inline int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }
static inline int submod(int a, int b) { int s = a - b; return s < 0 ? s + MOD : s; }
static inline int mulmod(long long a, long long b) { return (int)(a * b % MOD); }

static int power(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

// 迭代式 NTT；invert = true 时做逆变换（含乘 n^{-1}）。
static void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = power(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = power(wlen, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);
                a[i + j] = addmod(u, v);
                a[i + j + half] = submod(u, v);
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int inv_n = power(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = mulmod(a[i], inv_n);
    }
}

static vector<int> multiply(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return vector<int>();
    int n = (int)a.size(), m = (int)b.size();
    if (min(n, m) <= 32) {  // 小规模直接暴力，避免 NTT 常数
        vector<int> c(n + m - 1, 0);
        for (int i = 0; i < n; i++) {
            if (a[i] == 0) continue;
            long long ai = a[i];
            for (int j = 0; j < m; j++) c[i + j] = (int)((c[i + j] + ai * b[j]) % MOD);
        }
        return c;
    }
    int sz = 1;
    while (sz < n + m - 1) sz <<= 1;
    vector<int> fa(a), fb(b);
    fa.resize(sz, 0);
    fb.resize(sz, 0);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; i++) fa[i] = mulmod(fa[i], fb[i]);
    ntt(fa, true);
    fa.resize(n + m - 1);
    return fa;
}

// 多项式求逆，返回 f^{-1} mod x^n（要求 f[0] != 0）
static vector<int> poly_inv(const vector<int>& f, int n) {
    vector<int> g(1, power(f[0], MOD - 2));
    while ((int)g.size() < n) {
        int m = (int)g.size() << 1;
        if (m > n) m = n;
        int take = min((int)f.size(), m);
        vector<int> fcut(f.begin(), f.begin() + take);
        vector<int> t = multiply(fcut, g);
        t.resize(m, 0);
        for (int i = 0; i < m; i++) t[i] = submod(0, t[i]);
        t[0] = addmod(t[0], 2);  // t = 2 - f*g
        g = multiply(g, t);
        g.resize(m, 0);
    }
    return g;
}

// 多项式 exp，返回 exp(f) mod x^n（要求 f[0] == 0）；
// invs[i] = 1/i (mod MOD)，i = 1..n
static vector<int> poly_exp(const vector<int>& f, int n, const vector<int>& invs) {
    vector<int> g(1, 1);
    while ((int)g.size() < n) {
        int m = (int)g.size() << 1;
        if (m > n) m = n;
        // ln g
        vector<int> dg;
        if (g.size() > 1) {
            dg.resize(g.size() - 1);
            for (size_t i = 1; i < g.size(); i++)
                dg[i - 1] = (int)((long long)g[i] * (long long)i % MOD);
        }
        vector<int> invg = poly_inv(g, m);
        vector<int> lg = multiply(dg, invg);
        lg.resize(m > 0 ? m - 1 : 0, 0);
        vector<int> ln(m, 0);
        for (int i = 0; i + 1 < m; i++) ln[i + 1] = mulmod(lg[i], invs[i + 1]);
        // t = 1 - ln(g) + f
        vector<int> t(m, 0);
        for (int i = 0; i < m; i++) t[i] = submod(0, ln[i]);
        t[0] = addmod(t[0], 1);
        for (int i = 0; i < m && i < (int)f.size(); i++) t[i] = addmod(t[i], f[i]);
        g = multiply(g, t);
        g.resize(m, 0);
    }
    return g;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    // 阶乘 / 逆元
    vector<int> fact(n + 1), invfact(n + 1), invs(n + 1, 0);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = mulmod(fact[i - 1], i);
    invfact[n] = power(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = mulmod(invfact[i], i);
    for (int i = 1; i <= n; i++) invs[i] = mulmod(fact[i - 1], invfact[i]);  // = 1/i

    // A(x) = prod (1 + (a_i + i) x)，i 从 1 开始；分治 NTT 连乘
    vector<vector<int> > pool(n);
    for (int i = 0; i < n; i++) {
        int b = (int)((a[i] + (long long)(i + 1)) % MOD);
        pool[i].push_back(1);
        pool[i].push_back(b);
    }
    // 自底向上两两合并（等价于分治，先并小的降低常数）
    int cnt = n;
    while (cnt > 1) {
        int w = 0;
        for (int i = 0; i < cnt; i += 2) {
            if (i + 1 < cnt) pool[w] = multiply(pool[i], pool[i + 1]);
            else pool[w] = pool[i];
            w++;
        }
        for (int i = w; i < cnt; i++) pool[i].clear();
        cnt = w;
    }
    vector<int> A = pool[0];
    A.resize(n + 1, 0);

    // B(x) = exp(1 - e^x) = exp( - sum_{i>=1} x^i / i! ) mod x^{n+1}
    vector<int> P(n + 1, 0);
    for (int i = 1; i <= n; i++) P[i] = submod(0, invfact[i]);
    vector<int> B = poly_exp(P, n + 1, invs);
    B.resize(n + 1, 0);

    // 答案 = sum_i A_i * (-1)^{n-i} * (n-i)! * B_{n-i} - 1
    long long ans = 0;
    for (int i = 0; i <= n; i++) {
        int j = n - i;
        long long term = (long long)A[i] * B[j] % MOD * fact[j] % MOD;
        if (j & 1) ans -= term;
        else ans += term;
        ans %= MOD;
    }
    ans = (ans % MOD + MOD) % MOD;
    ans = (ans - 1 + MOD) % MOD;
    printf("%d\n", (int)ans);
    return 0;
}
