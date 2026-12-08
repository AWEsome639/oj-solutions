// UOJ #748 【UNR #6】机器人表演
// 标准 IO（附件仅 ex_show*.in/ans，无 .h / grader.cpp）
//
// 建模：把 T 的每个字符分为「匹配 S」或「落入 D」。一次操作插入的 0 在 1 前，
// 等价于被删掉的 2t 个字符按位置读出是一个 Dyck 词（前缀 #0>=#1，总数相等）。
// 于是 T 可行 <=> 存在 S 在 T 中的嵌入，使得对每个前缀 q:
//     #0_D(q) - #1_D(q) = B(q) - BS(i_q) >= 0,  其中 B=#0_T-#1_T, BS=S 的前缀和,
//     i_q = 已匹配的 S 前缀长度（BS(i_q) 由 i_q 唯一确定）。
// 注意 q 位置的「匹配与否」两种选择会给出同一个 T 的多条路径，
// 直接数路径会重复计数，所以这里做子集构造（确定化）后计数：状态 = 存活状态集合 A（位集）
// 加当前平衡 B，逐字符转移，每个 T 恰好一条确定路径 => 计数精确无重。
// 转移（c 为位的取值 0/1）：
//     A' = (A ∩ {i : BS(i) <= B'}) ∪ ((A ∩ {i : S[i]==c}) << 1)
//
// 复杂度：状态数 = 可达确定化状态数，理论上界 2^(n+1)（未证伪）；
// 实测 n=t=300：S 全 0 峰值 451 个状态；全 1 峰值 113101；交替 112201；
// 随机 01 串 >180s 未跑完 —— 满数据有 TLE 风险，见 uoj-748.md。
#include <cstdio>
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>

typedef unsigned long long u64;
static const int MOD = 998244353;

struct Key {
    u64 w[5];
    int b;
};
struct KeyHash {
    size_t operator()(const Key &k) const {
        u64 h = 1469598103934665603ULL;
        for (int i = 0; i < 5; ++i) {
            h ^= k.w[i];
            h *= 1099511628211ULL;
            h ^= h >> 29;
        }
        h ^= (u64)(k.b + 4096) * 0x9E3779B97F4A7C15ULL;
        h ^= h >> 31;
        h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33;
        return (size_t)h;
    }
};
struct KeyEq {
    bool operator()(const Key &a, const Key &b) const {
        if (a.b != b.b) return false;
        for (int i = 0; i < 5; ++i)
            if (a.w[i] != b.w[i]) return false;
        return true;
    }
};

int main() {
    int n, t;
    if (scanf("%d %d", &n, &t) != 2) return 0;
    static char buf[1024];
    if (scanf("%1023s", buf) != 1) return 0;
    std::string S(buf, buf + n);
    const int m = n + 2 * t;            // 目标串长度
    const int W = (n + 1 + 63) / 64;    // 位集字数（n<=300 => <=5）
    const int off = m + 2;

    std::vector<int> BS(n + 1, 0);      // BS[i] = S 前 i 位的前缀和

    std::vector<std::array<u64, 5> > maskLE(2 * off + 1);  // BS[i] <= v 的位集
    std::vector<std::array<u64, 5> > maskS(2);             // S[i] == c 的位集
    for (int i = 0; i < n; ++i) BS[i + 1] = BS[i] + (S[i] == '0' ? 1 : -1);
    for (int v = -off; v <= off; ++v) {
        std::array<u64, 5> mk;
        mk.fill(0);
        for (int i = 0; i <= n; ++i)
            if (BS[i] <= v) mk[i >> 6] |= (1ULL << (i & 63));
        maskLE[v + off] = mk;
    }
    for (int c = 0; c < 2; ++c) {
        std::array<u64, 5> mk;
        mk.fill(0);
        for (int i = 0; i < n; ++i)
            if ((S[i] == '0' ? 0 : 1) == c) mk[i >> 6] |= (1ULL << (i & 63));
        maskS[c] = mk;
    }

    std::unordered_map<Key, int, KeyHash, KeyEq> dp, nx;
    dp.reserve(1 << 12);
    nx.reserve(1 << 12);
    Key st;
    st.w[0] = 1;                        // 初始存活集合 {0}
    for (int i = 1; i < 5; ++i) st.w[i] = 0;
    st.b = 0;
    dp[st] = 1;

    for (int step = 0; step < m; ++step) {
        nx.clear();
        for (std::unordered_map<Key, int, KeyHash, KeyEq>::iterator it = dp.begin();
             it != dp.end(); ++it) {
            const Key &k = it->first;
            const int cnt = it->second;
            for (int c = 0; c < 2; ++c) {
                int b2 = k.b + (c == 0 ? 1 : -1);
                if (b2 < -off || b2 > off) continue;
                Key nk;
                nk.b = b2;
                bool empty = true;
                for (int i2 = 0; i2 < W; ++i2) {
                    u64 low = (i2 ? ((k.w[i2 - 1] & maskS[c][i2 - 1]) >> 63) : 0ULL);
                    u64 v = (k.w[i2] & maskLE[b2 + off][i2])
                          | ((k.w[i2] & maskS[c][i2]) << 1) | low;
                    nk.w[i2] = v;
                    if (v) empty = false;
                }
                for (int i2 = W; i2 < 5; ++i2) nk.w[i2] = 0;
                if (empty) continue;
                int &r = nx[nk];
                r += cnt;
                if (r >= MOD) r -= MOD;
            }
        }
        dp.swap(nx);
        if (dp.empty()) break;
    }

    // 接受条件：已匹配满 n 位且平衡回到 BS[n]（此时 D 的 0/1 各恰为 t 个）
    long long res = 0;
    const int tgt = BS[n];
    const u64 topBit = 1ULL << (n & 63);
    const int topWord = n >> 6;
    for (std::unordered_map<Key, int, KeyHash, KeyEq>::iterator it = dp.begin();
         it != dp.end(); ++it) {
        if (it->first.b != tgt) continue;
        if (!(it->first.w[topWord] & topBit)) continue;
        res += it->second;
        if (res >= MOD) res -= MOD;
    }
    printf("%lld\n", res % MOD);
    return 0;
}
