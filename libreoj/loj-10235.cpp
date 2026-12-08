// LibreOJ #10235 「一本通 6.6 练习 6」序列统计
// 原题：BZOJ 4403
// 编译：g++ -std=c++14 -O2 -Wall -Wextra -I/tmp/gshim -o /tmp/loj10235 work/easy/loj-10235.cpp
//
// ─────────────────────────── 推导（自己重推，未抄题解） ───────────────────────────
// 记 m = R - L + 1，即可选值域 [L, R] 的元素个数。
//
// ① 固定长度 k 的计数
//    一个长度 k 的单调不降序列 <=> 给出每个值 L+i 的出现次数 c_i (i = 0..m-1)，
//    满足 c_i >= 0 且 Σ c_i = k。给定这组计数，序列被唯一确定（先放 c_0 个 L，
//    再放 c_1 个 L+1，……），所以是双射。
//    非负整数解个数（隔板法）= C(k + m - 1, m - 1) = C(k+m-1, k)。
//
// ② 对长度 1..N 求和
//    S = Σ_{k=1}^{N} C(k+m-1, m-1)。
//    曲棍球棒恒等式：Σ_{j=r}^{M} C(j, r) = C(M+1, r+1)。取 r = m-1、j = k+m-1：
//      Σ_{k=0}^{N} C(k+m-1, m-1) = Σ_{j=m-1}^{N+m-1} C(j, m-1) = C(N+m, m)。
//    k = 0 那一项是 C(m-1, m-1) = 1（空序列），故
//      S = C(N+m, m) - 1。
//
// ③ 端点自检（公式必过）
//    N = 1        : C(m+1, m) - 1 = m，恰为 m 个单元素序列                    ✓
//    m = 1 (L=R)  : C(N+1, 1) - 1 = N，恰为 N 个常数序列                       ✓
//    N=2,L=1,R=2  : C(4,2)-1 = 5 = {1},{2},{1,1},{1,2},{2,2}                  ✓
//    N=1,L=4,R=5  : C(3,2)-1 = 2 = {4},{5}（官方样例第 1 组）                  ✓
//    N=2,L=4,R=5  : C(4,2)-1 = 5（官方样例第 2 组）                            ✓
//
// ④ 计算 C(N+m, m) mod p
//    p = 1000003 是质数；n = N+m <= 2·10^9 < p^2，用 Lucas 定理：
//      C(n,k) ≡ Π_i C(n_i, k_i) (mod p)，n_i,k_i 为 n,k 的 p 进制位。
//    每位 n_i < p，用 [0, p-1] 的阶乘/逆阶乘 O(1) 求；逆元用费马小定理
//    （p 为质数，fact[p-1] ≡ -1 mod p ≠ 0，可逆）。
//
// ⑤ 复杂度
//    预处理 O(p)，单组 O(log_p n)（n <= 2·10^9 < p^2 = 1.000006·10^12，p 进制最多 2 位）。
//    总时间 O(p + T·log_p n)，内存 O(p)（两个 int 数组，各约 4 MB）。
//
// ⑥ 数值安全
//    中间乘积一律 (long long) 相乘再取模；指数用 long long 且右移用 long long
//    （避免 "int >> b" 在 b >= 32 时的 UB，虽然本题指数 <= p-2）。无 clamp。
//    答案 = (C - 1 + p) % p 恒落在 [0, p-1]。
// ──────────────────────────────────────────────────────────────────────────────

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MOD = 1000003;  // 10^6 + 3，质数

static int fact[MOD];     // fact[i] = i! mod p, 0 <= i <= p-1
static int invfact[MOD];  // invfact[i] = (i!)^(-1) mod p

static ll pow_mod(ll a, ll e) {
    a %= MOD;
    ll r = 1 % MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;  // e 为 long long：不存在 int 移位 >= 32 的 UB
    }
    return r;
}

static void init_fact() {
    fact[0] = 1;
    for (int i = 1; i < MOD; ++i)
        fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    // 费马小定理求逆元：fact[p-1] ≡ -1 (mod p)，非零
    invfact[MOD - 1] = (int)pow_mod(fact[MOD - 1], MOD - 2);
    for (int i = MOD - 1; i >= 1; --i)
        invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
}

// C(n, k) mod p，要求 0 <= n < p
static int comb_small(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (int)((ll)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD);
}

// Lucas 定理：C(n, k) mod p
static int comb_lucas(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    ll res = 1;
    while (n > 0 || k > 0) {
        int ni = (int)(n % MOD);
        int ki = (int)(k % MOD);
        if (ki > ni) return 0;  // 该位无解 => 整体为 0
        res = res * comb_small(ni, ki) % MOD;
        n /= MOD;
        k /= MOD;
    }
    return (int)res;
}

static ll read_int() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * sign;
}

int main() {
    init_fact();
    int T = (int)read_int();
    while (T-- > 0) {
        ll N = read_int(), L = read_int(), R = read_int();
        ll m = R - L + 1;             // 可选值个数；题目保证 L <= R 故 m >= 1
        ll n = N + m;                 // n <= 2·10^9
        int c = comb_lucas(n, m);     // C(N+m, m) mod p
        int ans = (int)((c - 1LL + MOD) % MOD);  // 减去 k=0 的那一项
        printf("%d\n", ans);
    }
    return 0;
}
