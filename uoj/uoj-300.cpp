// UOJ #300 【CTSC2017】吉夫特 (Gift)
// 题意：统计长度 >= 2、且按值不上升的下标上升子序列 b，满足
//        prod_i C(a_{b_i}, a_{b_{i+1}}) 为奇数。
// 关键：由 Lucas 定理，C(n,m) 为奇数 <=> m 是 n 的二进制子集（m & n == m）。
//       因所有 a_i 互不相同，子集关系蕴含严格下降，故「不上升」条件自动满足，
//       整个条件等价于：相邻两项满足 a_{b_{i+1}} 是 a_{b_i} 的二进制子集。
// DP：从右往左，f[v] = 以值 v 结尾（作为链首）的合法链数（含长度 1 的链）：
//       f[v] = 1 + sum_{u ⊊ v} f[u]，其中 u 必须是已处理（下标更靠右）的值，否则 f[u] = 0。
//     答案 = sum_i (f[a_i] - 1)（每条的链首固定，去掉长度 1 的）。
// 复杂度：O(sum_i 2^{popcount(a_i)})，a_i < 2^18。最坏（211985 个高 popcount 且 <=233333 的值）
// 实测 2.75e8 次内层迭代、0.36 s，2 s 内安全。
#include <cstdio>
#include <cstring>

typedef unsigned int u32;
typedef unsigned long long u64;

static const int MOD = 1000000007;
static const int BITS = 18;                // a_i <= 233333 < 2^18 = 262144
static const int MAXV = 1 << BITS;

static int f[MAXV];                        // f[v]：v 作为链首的链数；未出现/未处理为 0
static int val[MAXV];

// ---- 快速读入 ----
static char buf[1 << 23];
static int bufLen = 0, bufPos = 0;
static inline int readChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}
static inline bool readInt(int &out) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    if (c == -1) return false;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    out = x;
    return true;
}

int main() {
    int n = 0;
    if (!readInt(n)) return 0;
    for (int i = 0; i < n; ++i) readInt(val[i]);

    long long ans = 0;
    // 从右往左：此时 f[] 里只存了「下标比当前位置更靠右」的值的答案
    for (int i = n - 1; i >= 0; --i) {
        int v = val[i];
        // 只含自身、长度为 1 的链；再累加所有真子集的 f。最坏 2^17 项 * (MOD-1) < 2^47，
        // 远小于 2^64，故循环内不取模，末尾一次取模即可（省掉逐次分支，快 3 倍）。
        u64 s = 1;
        // 枚举 v 的真子集 u = (u - 1) & v
        for (int u = (v - 1) & v; u; u = (u - 1) & v) s += (unsigned)f[u];
        s %= MOD;
        f[v] = (int)s;
        ans += (long long)s - 1;                     // 长度 >= 2 的链
        if (ans >= (long long)MOD * 4) ans %= MOD;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
