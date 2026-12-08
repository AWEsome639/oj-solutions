// LibreOJ #2264 「CTSC2017」吉夫特  (n <= 211985, 1 <= a_i <= 233333, a_i 互不相同)
//
// 【我的推导】
// 1) Lucas 定理: 对素数 p=2, C(n,m) mod 2 = prod C(n_i,m_i) mod 2 (n_i,m_i 为二进制位).
//    每个 C(n_i,m_i) 取 0/1; 由 n_i,m_i in {0,1} 得 C(0,1)=0, 其余三种 =1.
//    => C(n,m) 为奇数 <=> 不存在某位 n_i=0 而 m_i=1 <=> m 的二进制是 n 的二进制子集
//       (记 m ⊆ n, 即 (n & m) == m).
// 2) 于是合法子序列的相邻两项 (前值 v, 后值 u) 必须满足 u ⊊ v (真子集).
//    真子集 => u < v 严格成立, 所以"不上升"条件自动满足(题面还给了 a_i 互不相同,
//    故相邻两项必不相等), 无需额外判断; 也不可能出现 u = v.
// 3) 计数: 令 g[v] = 以"值为 v 的那个位置"为起点、往右延伸的合法链数(长度 >= 1, 单点算 1).
//    从右往左扫: 到位置 i(值 v)时, 右侧位置都已处理完 => g[m] 非零当且仅当 m 在右侧出现过.
//        g[v] = 1 + Σ_{m 是 v 的真子集} g[m]
//    答案 = Σ_i (g[a_i] - 1)   (减掉长度 1; 每个长度 >=2 的合法子序列按起点唯一计入)
//    反之若从左往右扫, 需要枚举"超集", 代价 2^(B-popcount) 会爆; 所以必须从右往左.
// 4) 复杂度: B = 18 位(2^18 = 262144 > 233333),
//    Σ_i 2^popcount(a_i) <= Σ_{v<2^18} 2^popcount(v) = 3^18 ≈ 3.87e8, 内存 O(max a).
//    真实最坏(受 n <= 211985 限制)约 3.8e8 次枚举, C++ -O2 可过.
//
// 注意: 不使用任何移位超过 31 的写法; 值域 < 2^18, 无 UB 风险.

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;  // 1e9+7

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    int maxa = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        if (a[i] > maxa) maxa = a[i];
    }
    vector<int> g(maxa + 1, 0);   // g[v]: 以值 v 为起点的合法链数 (尚未出现的位置为 0)
    long long ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        int v = a[i];
        long long s = 1;  // 链 {v} 本身 (长度 1)
        // 枚举 v 的全部真子集 m = ((m-1) & v) 递减, 覆盖所有 m ⊊ v (含 0)
        for (int m = (v - 1) & v;; m = (m - 1) & v) {
            s += g[m];
            if (m == 0) break;
        }
        s %= MOD;
        g[v] = (int)s;
        ans += s - 1;      // 只统计长度 >= 2 的链
        ans %= MOD;
        if (ans < 0) ans += MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
