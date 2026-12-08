// UOJ #370 - 滑稽树上滑稽果
// 题意：给 n 个数 a_i，构成任意有根树，根的滑稽度 = a_root，
//       其它点 = a_v and 父亲的滑稽度，最小化所有滑稽度之和。
//
// 模型：
// 1) 树可换成链不劣：把树按拓扑序（祖先先出现）排成链，点 v 的链前缀集合
//    包含它在树上的祖先集合，与集合变大 => AND 只减不增，所以链最优。
// 2) 于是答案 = min over 排列 p 的 sum_i pref_i，pref_i = AND(a_{p1..pi})。
// 3) 设 g = AND 全部 a_i（g 的每个位在任意前缀 AND 里都在，必贡献 n*g）。
//    只看 ~g 位：v_1 = a_root&~g，v_{i+1} = v_i & (a_k&~g)，到 0 结束，
//    sum pref = n*g + sum v_i（非零项）。
// 4) 每一步取 m(u)=min_a(u&a) 最优：同一后继元素序列下掩码包含关系保持
//    (v1⊆v2 => v1&b ⊆ v2&b)，逐项不超过，故贪心最优。
//    G(0)=0, G(u)=u+G(m(u))；答案 = n*g + min_i G(a_i&~g)。
// 5) m(u) = u - max_a(u & ~a)。令 C={~a}，Q[x] = 是否存在 c∈C 且 c⊇x
//    （超集 SOS，O(18*2^18)）。查询 u：从高位到低位贪心把位并进 P，
//    若 Q[P|bit] 为真则该位在最大值里 —— O(18)/次；全部 u 递推 O(18*2^18)。
#include <algorithm>
#include <climits>
#include <cstdio>
#include <vector>

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    std::vector<int> a((size_t)n);
    int g = -1;   // 全部 a_i 的 AND（-1 = 全 1）
    int mx = 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[(size_t)i]) != 1) return 0;
        g &= a[(size_t)i];
        if (a[(size_t)i] > mx) mx = a[(size_t)i];
    }
    const int B = 18;              // a_i <= 2e5 < 2^18
    const int SZ = 1 << B;
    const int FULL = SZ - 1;

    // C = {FULL ^ a_i}；Q[v]=1 表示存在 c∈C, c ⊇ v
    std::vector<unsigned char> Q((size_t)SZ, 0);
    for (int i = 0; i < n; i++) Q[(size_t)(FULL ^ a[(size_t)i])] = 1;
    for (int b = 0; b < B; b++)
        for (int m = 0; m < SZ; m++)
            if (!((m >> b) & 1)) {
                unsigned char &dst = Q[(size_t)m];
                unsigned char src = Q[(size_t)(m | (1 << b))];
                if (!dst && src) dst = 1;
            }

    // G[u] = u + G[m(u)]，u <= mx
    std::vector<long long> G((size_t)mx + 1, 0);
    for (int u = 1; u <= mx; u++) {
        int P = 0;                     // max over a of (u & ~a)
        for (int b = B - 1; b >= 0; b--)
            if ((u >> b) & 1) {
                int cand = P | (1 << b);
                if (Q[(size_t)cand]) P = cand;
            }
        int v = u - P;                 // m(u) = u & (~P 的补) = u - P
        // u > 0 且 g 为 0 时必有 v < u；v 必为 u 的子掩码，故 v <= mx
        G[(size_t)u] = (long long)u + G[(size_t)v];
    }

    long long best = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        int u = a[(size_t)i] & (FULL ^ g);
        long long c = G[(size_t)u];
        if (c < best) best = c;
    }
    printf("%lld\n", (long long)n * (long long)g + best);
    return 0;
}
