// UOJ #838 龙门对决
// 题意：树上连通子图 H，要求 |H| >= 2*alpha(H)，求方案数 mod 998244353。
// 观察：树是二分图，两侧均为独立集 => alpha(H) >= ceil(|H|/2)。
//   |H| 为奇数时 2*alpha >= |H|+1 > |H|，恒不合法；
//   |H| 为偶数（记为 2k）时合法 <=> alpha = k <=> (König) 最大匹配 = k <=> H 有完美匹配。
// 故问题化为：统计含完美匹配的连通子树（点集）个数。
// DP（以 1 为根，按“最高点”唯一归属统计）：
//   A[v] = 连通点集 S⊆sub(v)，v∈S，S 有完美匹配 的方案数；
//   B[v] = 连通点集 S⊆sub(v)，v∈S，S\{v} 有完美匹配（v 暴露）的方案数。
//   B[v] = Π_c (1 + A[c])                       （v 暴露，孩子各自完美匹配或不选）
//   A[v] = Σ_c B[c] * Π_{c'≠c}(1 + A[c'])       （v 与唯一一个孩子 c 配對，其余各自完美匹配或不选）
// 答案 = Σ_v A[v]。O(n)。
#include <cstdio>
#include <vector>

static const int MOD = 998244353;

namespace io {
static const int BS = 1 << 16;
static char buf[BS];
static int blen = 0, bpos = 0;
static inline int gc() {
    if (bpos >= blen) {
        blen = (int)fread(buf, 1, (size_t)BS, stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return (unsigned char)buf[bpos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
}  // namespace io

int main() {
    int n = io::readInt();
    if (n <= 0) {
        std::printf("0\n");
        return 0;
    }
    if (n == 1) {
        std::printf("0\n");
        return 0;
    }
    size_t ecMax = (size_t)(n - 1) * 2;
    std::vector<int> head((size_t)n + 1, -1);
    std::vector<int> to(ecMax), nxt(ecMax);
    int ec = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u = io::readInt(), v = io::readInt();
        to[(size_t)ec] = v;
        nxt[(size_t)ec] = head[(size_t)u];
        head[(size_t)u] = ec++;
        to[(size_t)ec] = u;
        nxt[(size_t)ec] = head[(size_t)v];
        head[(size_t)v] = ec++;
    }

    // 迭代求先序序列（父先于子），再逆序做后序 DP，避免递归爆栈
    std::vector<int> par((size_t)n + 1, 0);
    std::vector<int> order;
    order.reserve((size_t)n);
    order.push_back(1);
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        for (int e = head[(size_t)v]; e != -1; e = nxt[(size_t)e]) {
            int u = to[(size_t)e];
            if (u == par[(size_t)v]) continue;
            par[(size_t)u] = v;
            order.push_back(u);
        }
    }

    std::vector<int> A((size_t)n + 1, 0), B((size_t)n + 1, 0);
    long long ans = 0;
    for (size_t idx = order.size(); idx-- > 0;) {
        int v = order[idx];
        long long cur = 1;  // Π (1 + A[c])
        long long acc = 0;  // Σ_c B[c] * Π_{c'≠c} (1 + A[c'])
        for (int e = head[(size_t)v]; e != -1; e = nxt[(size_t)e]) {
            int u = to[(size_t)e];
            if (u == par[(size_t)v]) continue;
            long long onePlusA = (long long)A[(size_t)u] + 1;
            if (onePlusA >= MOD) onePlusA -= MOD;
            acc = (acc * onePlusA + (long long)B[(size_t)u] * cur) % MOD;
            cur = cur * onePlusA % MOD;
        }
        A[(size_t)v] = (int)acc;
        B[(size_t)v] = (int)cur;
        ans += acc;
        if (ans >= (long long)MOD * MOD) ans %= MOD;
    }
    std::printf("%lld\n", ans % MOD);
    return 0;
}
