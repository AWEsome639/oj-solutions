// LibreOJ #6160 「美团 CodeM 初赛 Round A」二分图染色
//
// 题意：K_{n,n} 的每条边染 R/B/G 三色之一，要求任意两条红边不共端点、
//       任意两条蓝边不共端点。求方案数 mod 1e9+7。
//
// 关键转化：红边集合 R 与蓝边集合 B 必须各自是匹配（matching），
//           且 R ∩ B = ∅（边不交；两个匹配允许共用顶点！）。绿边由 (R,B)
//           唯一确定，故 Ans = #{ (R,B) : R,B 匹配, R∩B=∅ }。
//
// 容斥：对"公共边集合" S 做容斥。S 必须是匹配，|S|=s 的 S 有 N_s = C(n,s)^2 s! 个；
//       固定 S 后满足 S ⊆ R∩B 的有序对 (R,B) 数为 g(n-s)^2，其中
//         g(m) = K_{m,m} 的匹配数 = sum_{k=0..m} C(m,k)^2 k!   （= m 元集部分置换数）
//       故  Ans = sum_{s=0}^{n} (-1)^s * C(n,s)^2 * s! * g(n-s)^2 .
//
// g 的 O(n) 递推（见 loj6160_proof.md 的 OGF 证明）：
//        g(0)=1, g(1)=2, g(m) = 2m*g(m-1) - (m-1)^2*g(m-2)
//
// 复杂度 O(n) 时间，O(n) 空间（一个 int 数组存逆阶乘）。
// C++14，无 std::gcd/clamp/optional 依赖。

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MOD = 1000000007;  // 1e9+7，素数

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 0) { printf("0\n"); return 0; }   // 非法输入保护（题面 n>=0）
    // n = 0 也走通用流程：空图只有 1 种染色（空方案），结果自然得 1。

    /* ---------- 1. n! mod p ---------- */
    ll factn = 1;
    for (int i = 1; i <= n; ++i) factn = factn * (ll)i % MOD;

    /* ---------- 2. 逆阶乘表 invfact[i] = 1/i! mod p ---------- */
    // 只需一个数组：invfact[s] 与 invfact[n-s] 都是随机访问。
    vector<int> invfact((size_t)n + 1);
    {
        ll b = factn, e = MOD - 2, r = 1;   // r = factn^(p-2) = 1/n!
        while (e) {
            if (e & 1LL) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        invfact[n] = (int)r;
    }
    for (int i = n; i >= 1; --i)
        invfact[i - 1] = (int)((ll)invfact[i] * (ll)i % MOD);

    /* ---------- 3. 主和式 ---------- */
    // T_s = C(n,s)^2 * s! = (n!)^2 / ( s! * ((n-s)!)^2 )
    const ll sq = factn * factn % MOD;   // (n!)^2，两个 <1e9+7 的数相乘 <1e18，不溢出
    ll ans = 0;
    ll gprev = 0;  // g(-1) 视作 0（递推 m>=1 时 (m-1)^2 项系数为 0）
    ll gcur = 1;   // g(0) = 1
    for (int s = n; s >= 0; --s) {
        const int m = n - s;             // m 从 0 递增到 n
        // T_s
        ll T = sq * (ll)invfact[s] % MOD;
        T = T * (ll)invfact[m] % MOD;
        T = T * (ll)invfact[m] % MOD;    // 注意 invfact[m] 用两次（平方）
        // g(m)^2
        ll term = T * gcur % MOD * gcur % MOD;
        if (s & 1) ans -= term;          // (-1)^s
        else       ans += term;
        if (ans >= MOD) ans -= MOD;      // 保持在 (-MOD, MOD) 内，防连续累加溢出
        else if (ans <= -MOD) ans += MOD;
        // 推进 g: g(m+1) = 2(m+1)*g(m) - m^2*g(m-1)
        ll mm = (ll)m;
        ll gnext = ((2LL * (mm + 1) % MOD) * gcur % MOD
                    - (mm * mm % MOD) * gprev % MOD + MOD) % MOD;
        gprev = gcur;
        gcur = gnext;
    }
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
