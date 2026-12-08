// UOJ #682 【UR #22】月球铁轨
// 标准题（标准输入输出，非交互、无 SPJ、无需 grader）
//
// 关键恒等式（线性代数，逐位贪心）：
//   区间 [l,r] 的可达值集合 = v ^ span{c_l..c_r}，其中 v = P[r]^P[l-1]，
//   P 为 a 的前缀异或，c_i = a_i ^ b_i。设该 span 的 RREF 基为 {u_p}（主元 p），
//   K = XOR 全部基向量，则最优（最大）稳定度
//        M(l,r) = K ^ ( v ^ XOR_{p 为主元且 v_p=1} u_p )
//   即先只对“主元位为 1”的原 v 位做消元，再整体异或 K。
//   若 span 已满秩（=整个 2^m 空间），则 M = 2^m-1，可直接截断。
//
// 本文件策略：
//   1) 若全部 c_i == 0（即 a_i == b_i），M = P[r]^P[l-1]，用 01-trie 计数 + 二分求第 k 小；
//   2) 否则按左端点枚举，增量维护 RREF 基，满秩即截断，收集所有非满秩区间的 M，
//      若收集数不超上限则排序取第 k 小（满秩区间全部等于 2^m-1）；
//   3) 若收集被截断（例如大量 c_i 线性相关、秩长期不涨），退回“二分答案 + 逐区间计数”。

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>

typedef long long ll;

static int n;
static ll KTH;
static int m;              // 值域位数（由数据推出）
static uint32_t maxMask;   // 2^m - 1
static std::vector<uint32_t> A, Bv, Cv, P;

static inline int highbit(uint32_t x) { return 31 - __builtin_clz(x); }

// ---------- 情形 1：全部 c_i == 0，等价于“前 n+1 个前缀异或的第 k 小点对异或” ----------
namespace trie_path {
    static std::vector<int> ch0, ch1, cnt;
    static int nodes;
    static void init(int cap) {
        ch0.assign((size_t)cap, 0);
        ch1.assign((size_t)cap, 0);
        cnt.assign((size_t)cap, 0);
        nodes = 1; // 0 为空指针，根为 1
    }
    static void insert(uint32_t x) {
        int u = 1;
        cnt[u]++;
        for (int b = m - 1; b >= 0; --b) {
            int &nx = ((x >> b) & 1u) ? ch1[u] : ch0[u];
            if (!nx) { nx = ++nodes; }
            u = nx;
            cnt[u]++;
        }
    }
    // 已插入的 y 中满足 (x^y) < lim 的个数
    static ll query(uint32_t x, uint32_t lim) {
        int u = 1;
        ll res = 0;
        for (int b = m - 1; b >= 0 && u; --b) {
            if (!u) break;
            int xb = (int)((x >> b) & 1u);
            int lb = (int)((lim >> b) & 1u);
            if (lb) {
                // lim 该位为 1：异或该位为 0 的分支整枝计入
                int same = xb ? ch1[u] : ch0[u];
                if (same) res += cnt[same];
                u = xb ? ch0[u] : ch1[u]; // 异或该位为 1 的分支继续
            } else {
                u = xb ? ch1[u] : ch0[u];
            }
        }
        return res;
    }
    static ll countLess(uint32_t lim) { // 统计 i<j 且 P_i^P_j < lim
        if (lim == 0) return 0;
        if (lim > maxMask) { // >= 2^m：全部点对
            ll t = (ll)(n + 1);
            return t * (t - 1) / 2;
        }
        init((size_t)(n + 2) * (size_t)(m + 1));
        ll tot = 0;
        insert(P[0]);
        for (int i = 1; i <= n; ++i) {
            tot += query(P[i], lim);
            insert(P[i]);
        }
        return tot;
    }
}

// ---------- 情形 2/3：通用 ----------
struct Basis {
    uint32_t bs[32];
    uint32_t K;
    int rank;
    void reset() { memset(bs, 0, sizeof(bs)); K = 0; rank = 0; }
    // 返回 true 表示秩增加
    bool insert(uint32_t x) {
        uint32_t v = x;
        for (int p = m - 1; p >= 0; --p)
            if (bs[p] && ((v >> p) & 1u)) v ^= bs[p];
        if (!v) return false;
        int p = highbit(v);
        for (int q = p + 1; q < m; ++q)
            if (bs[q] && ((bs[q] >> p) & 1u)) { bs[q] ^= v; K ^= v; }
        bs[p] = v;
        K ^= v;
        rank++;
        return true;
    }
    inline uint32_t opt(uint32_t val) const { // M = K ^ phi(val)
        uint32_t w = val;
        for (int p = 0; p < m; ++p)
            if (bs[p] && ((val >> p) & 1u)) w ^= bs[p];
        return K ^ w;
    }
};

int main() {
    if (scanf("%d %lld", &n, &KTH) != 2) return 1;
    A.resize(n + 1); Bv.resize(n + 1); Cv.resize(n + 1); P.assign(n + 1, 0);
    uint32_t mx = 0;
    for (int i = 1; i <= n; ++i) { unsigned x; scanf("%u", &x); A[i] = x; if (x > mx) mx = x; }
    for (int i = 1; i <= n; ++i) { unsigned x; scanf("%u", &x); Bv[i] = x; if (x > mx) mx = x; }
    m = mx ? (highbit(mx) + 1) : 1;
    maxMask = (m >= 32) ? 0xFFFFFFFFu : (((uint32_t)1 << m) - 1);

    bool allc0 = true;
    for (int i = 1; i <= n; ++i) {
        Cv[i] = A[i] ^ Bv[i];
        if (Cv[i]) allc0 = false;
        P[i] = P[i - 1] ^ A[i];
    }

    if (allc0) {
        ll totalPairs = (ll)(n + 1) * n / 2;
        if (KTH > totalPairs) KTH = totalPairs;
        uint32_t lo = 0, hi = maxMask;
        while (lo < hi) {
            uint32_t mid = lo + (hi - lo) / 2;
            if (trie_path::countLess(mid + 1) >= KTH) hi = mid; else lo = mid + 1;
        }
        printf("%u\n", (unsigned)lo);
        return 0;
    }

    // 收集所有“未满秩”区间的 M
    const size_t CAP = 12000000u;
    std::vector<uint32_t> vals;
    vals.reserve(std::min<size_t>(CAP, (size_t)n * (size_t)(m + 2) + 16));
    bool truncated = false;
    Basis bas;
    for (int l = 1; l <= n && !truncated; ++l) {
        bas.reset();
        for (int r = l; r <= n; ++r) {
            bas.insert(Cv[r]);
            if (bas.rank == m) break;
            uint32_t val = P[r] ^ P[l - 1];
            if (vals.size() < CAP) vals.push_back(bas.opt(val));
            else { truncated = true; break; }
        }
    }

    if (!truncated) {
        size_t s = vals.size();
        if (KTH <= (ll)s) {
            std::nth_element(vals.begin(), vals.begin() + (KTH - 1), vals.end());
            printf("%u\n", (unsigned)vals[KTH - 1]);
        } else {
            printf("%u\n", (unsigned)maxMask);
        }
        return 0;
    }

    // 兜底：二分答案 + 逐区间计数（慢，但正确）
    auto countLE = [&](uint32_t X) -> ll {
        ll tot = 0;
        Basis b2;
        for (int l = 1; l <= n; ++l) {
            b2.reset();
            for (int r = l; r <= n; ++r) {
                bool grew = b2.insert(Cv[r]);
                if (grew && b2.rank == m) {
                    if (maxMask <= X) tot += (ll)(n - r + 1);
                    break;
                }
                if (b2.opt(P[r] ^ P[l - 1]) <= X) tot++;
            }
        }
        return tot;
    };
    uint32_t lo = 0, hi = maxMask;
    while (lo < hi) {
        uint32_t mid = lo + (hi - lo) / 2;
        if (countLE(mid) >= KTH) hi = mid; else lo = mid + 1;
    }
    printf("%u\n", (unsigned)lo);
    return 0;
}
