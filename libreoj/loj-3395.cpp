// LibreOJ #3395 「2020-2021 集训队作业」Yet Another Permutation Problem
// ---------------------------------------------------------------------------
// 操作：取出一个数，放到排列开头或末尾。问对每个 k=0..n-1，至多 k 次操作
// 能得到的排列数 (mod m)。
//
// 一、最少操作数 = n - L(π)，L 为最长「连续上升段」长度
//   (⇐) 任取 π 的一个长度 L 的连续上升子数组 B（值严格递增），其余元素集合
//       A (放前面)、C (放后面) 随便排序：B 的元素不作操作，C 从左到右依次
//       "移到末尾"，A 从右到左依次 "移到开头"，共 n-L 次即可构造出来。
//   (⇒) 只被移到开头的那批元素最终占据最前 |F| 个位置（按最后一次前移的时机
//       逆序），只被移到末尾的占最后 |B| 个位置，从未被移动的元素在原位上
//       保持相对次序（即值递增）且始终连续，构成最终排列中间的一段连续上升
//       段。故被移动次数 ≥ n - (该段长度) ≥ n - L(π)。
//   ⇒ 至多 k 次可达 ⇔ n - L(π) ≤ k ⇔ L(π) ≥ n-k。
//
// 二、令 S[m] = #杂排列（long long）满足所有极大上升段长度 ≤ m，则
//   ans[k] = n! - S[n-k-1]      (m=0 时 S[0]=0, n≥1)
//
// 三、S[m] 的容斥（自证，不是背的公式）
//   对位置集合 E ⊆ [n-1]，记 M(E) = #排列使 E 中每个位置 i 都有 π_i < π_{i+1}。
//   把 E 联通的位置并成连续块，块大小为 s_1..s_q（拼成 n 的一个 composition），
//   则 M(E) = n! / ∏ s_i!（块内值递增，只需决定各块拿哪些值）。
//   记 G(U) = #排列其上升位置集合恰为 U，则 M(E) = Σ_{U ⊇ E} G(U)，Möbius 反演
//       G(U) = Σ_{E ⊇ U} (-1)^{|E|-|U|} M(E)。
//   要求的 S[m] = Σ_{U : U 诱导的 composition 各块 ≤ m} G(U)。先按「下降切割」
//   的 composition (s_i ≤ m) 枚举，再允许相邻块合并（合并 = 把这些切点从 E 中
//   去掉，符号 (-1)^{合并次数}），求和后每个块独立地贡献
//       c_m(t) = Σ_{t 拆成若干块、每块 ≤ m} (-1)^{块数 - 1}。
//   而 Σ_{t 拆成若干块、每块 ≤ m} (-1)^{块数} = [x^t] 1/(1 + (x + ... + x^m))
//       = [x^t] (1-x)/(1 - x^{m+1})，
//   ⇒ c_m(t) = [t ≡ 1 (mod m+1)] - [t ≡ 0 (mod m+1)]。
//   于是 S[m] = n! [x^n] 1/(1 - A_m(x))，A_m(x) = Σ_t c_m(t) x^t / t!。
//   令 f = S[m]/n! 的 EGF 系数，则 f_0 = 1，f_j = Σ_t c_m(t)/t! * f_{j-t}。
//
// 四、复杂度：c_m 只有 O(n/(m+1)) 个非零项 ⇒ Σ_m O(n·n/(m+1)) = O(n^2 log n)。
//   n ≤ 1000 ⇒ 约 8e6 次乘加。m ≥ 1e8 > n 是素数 ⇒ 1!..n! 全可逆 (费马小定理)。
//   乘法 < (1e9+9)^2 ≈ 1e18 < 9.22e18，long long 不溢出；无任何 clamp。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

typedef long long i64;

// 模乘：mod ≤ 1e9+9 ⇒ 乘积 ≤ ~1e18，i64 安全
static inline i64 mulm(i64 a, i64 b, i64 mod) { return (i64)((a * b) % mod); }

static i64 powmod(i64 b, i64 e, i64 mod) {
    i64 r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = mulm(r, b, mod);
        b = mulm(b, b, mod);
        e >>= 1;              // e 为 long long，移位恒为 1 位（非 UB）
    }
    return r;
}

int main() {
    int n;
    i64 mod;
    if (scanf("%d %lld", &n, &mod) != 2) return 1;

    // 阶乘 / 阶乘逆元
    vector<i64> fact(n + 1), invfact(n + 1);
    fact[0] = 1 % mod;
    for (int i = 1; i <= n; ++i) fact[i] = mulm(fact[i - 1], (i64)i, mod);
    invfact[n] = powmod(fact[n], mod - 2, mod);
    for (int i = n; i >= 1; --i) invfact[i - 1] = mulm(invfact[i], (i64)i, mod);

    vector<i64> S(n, 0);          // S[m]，m = 0..n-1
    vector<i64> f(n + 1, 0);
    vector<pair<int, i64> > nz;   // 非零项 (t, c_m(t)/t!)
    nz.reserve(n + 1);

    for (int lim = 1; lim <= n - 1; ++lim) {
        const int md = lim + 1;
        nz.clear();
        for (int t = 1; t <= n; ++t) {
            const int r = t % md;
            int c = 0;
            if (r == 1) c += 1;
            if (r == 0) c -= 1;
            if (c == 0) continue;
            i64 a = (c > 0) ? invfact[t] : (mod - invfact[t]) % mod;
            nz.push_back(make_pair(t, a));
        }
        f[0] = 1;
        for (int j = 1; j <= n; ++j) {
            i64 s = 0;                        // 项数 ≤ n，每项 < mod ⇒ 和 < 1e12
            for (size_t idx = 0; idx < nz.size() && nz[idx].first <= j; ++idx) {
                const pair<int, i64>& e = nz[idx];
                s += mulm(e.second, f[j - e.first], mod);
            }
            f[j] = s % mod;
        }
        S[lim] = mulm(f[n], fact[n], mod);
    }

    string out;
    out.reserve((size_t)n * 12);
    char buf[32];
    for (int k = 0; k < n; ++k) {
        const int m = n - k - 1;              // 允许的最大上升段长度
        const i64 sv = (m == 0) ? 0 : S[m];   // m=0: 只有全降排列不满足(m≥1)，故 S=0
        i64 ans = fact[n] - sv;
        ans %= mod;
        if (ans < 0) ans += mod;
        snprintf(buf, sizeof(buf), "%lld\n", ans);
        out += buf;
    }
    fputs(out.c_str(), stdout);
    return 0;
}
