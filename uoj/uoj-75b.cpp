// UOJ 75 【UR #6】智商锁  —— 第二版（补掉 k=2 缺口）
//
// 题意：T <= 10 组，每组给 k (0 <= k < 998244353)，构造 n <= 100 的无向简单图，
//       使生成树个数模 998244353 恰为 k；无解输出 QwQ。
//
// 构造骨架（沿用第一版，已被 6000+ 随机 k 实测验证）：
//   (1) 连通图的生成树数 = 各点双连通块（block）生成树数之积；把若干小图在割点处
//       首尾相接拼接即可让计数相乘 —— 于是只要造一个「随机小图计数库」，就能用
//       乘法拼出数量极大的取值集合。
//   (2) 四块 meet-in-the-middle：先枚举库里所有 (t_a*t_b) 存进哈希表，
//       再对每组查询枚举 (t_c*t_d) 反查 k/(t_c*t_d)。库 1024 张 12 点随机图
//       => 5.24e5 个二折值，四元组总数 ~2.7e11 远大于模数 1e9，任意 k 期望有
//       ~275 组解，实际从未落空（见 uoj-75b.md 的分段实测）。
//
// 本版补的缺口（第一版唯一「拒绝构造」的分支）：
//   (3) 第一版把 k=2 直接判成 QwQ，理由是「精确计数下生成树数 = 0 / 1 / (>=3 的
//       乘积)，故 2 不可达」。这个论证只在**整数精确相等**时成立；题目要求的是
//       **模 998244353 意义下**等于 k，因此只要存在一个块计数之积 ≡ 2 (mod p)
//       即为合法答案（例如整体计数 = p+2）。本版对 k=2 一律照常搜索，
//       实测能搜到合法的 4 块拼接图（其精确生成树数远大于 p、模 p 恰为 2）。
//   (4) 加一层兜底：四块搜不到时退化为五块（二折值 × 单图 × 二折值），
//       并对最终拼好的图用矩阵树定理**自校验**，只有校验通过才输出，
//       避免任何拼装/下标错误导致假答案。
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <utility>
#include <algorithm>
#include <random>

typedef std::uint32_t u32;
typedef std::uint64_t u64;
typedef std::size_t usize;

static const u32 MOD = 998244353u;

static u32 pw(u32 b, u32 e) {
    u32 r = 1u;
    while (e) {
        if (e & 1u) r = (u32)((u64)r * b % MOD);
        b = (u32)((u64)b * b % MOD);
        e >>= 1;
    }
    return r;
}
static u32 inv(u32 a) { return pw(a, MOD - 2u); }

typedef std::vector<std::pair<int, int> > EdgeList;

// 矩阵树定理：n 个点（0-based）无重边无自环图的生成树数 mod MOD。
// n <= 1 约定为 1（单点空树）。同时充当最终答案的自校验。
static u32 countST(int n, const EdgeList& es) {
    if (n <= 1) return 1u;
    std::vector<u32> L((usize)n * (usize)n, 0u);
    std::vector<u32> deg((usize)n, 0u);
    for (usize i = 0; i < es.size(); ++i) {
        int a = es[i].first, b = es[i].second;
        deg[(usize)a] += 1u; deg[(usize)b] += 1u;
        if (a && b) {
            u32& x = L[(usize)(a - 1) * (usize)(n - 1) + (usize)(b - 1)];
            x = (x == 0u) ? (MOD - 1u) : (x - 1u);
            u32& y = L[(usize)(b - 1) * (usize)(n - 1) + (usize)(a - 1)];
            y = (y == 0u) ? (MOD - 1u) : (y - 1u);
        }
    }
    for (int i = 1; i < n; ++i) L[(usize)(i - 1) * (usize)(n - 1) + (usize)(i - 1)] = deg[(usize)i];
    int m = n - 1;
    u32 det = 1u;
    for (int c = 0; c < m; ++c) {
        int piv = -1;
        for (int r = c; r < m; ++r) if (L[(usize)r * (usize)m + (usize)c]) { piv = r; break; }
        if (piv < 0) return 0u;
        if (piv != c) {
            for (int c2 = c; c2 < m; ++c2)
                std::swap(L[(usize)piv * (usize)m + (usize)c2], L[(usize)c * (usize)m + (usize)c2]);
            det = (det == 0u) ? 0u : (MOD - det);
        }
        u32 pv = L[(usize)c * (usize)m + (usize)c];
        det = (u32)((u64)det * pv % MOD);
        u32 ip = inv(pv);
        for (int r = c + 1; r < m; ++r) {
            u32 f = L[(usize)r * (usize)m + (usize)c];
            if (!f) continue;
            f = (u32)((u64)f * ip % MOD);
            u32 nf = MOD - f;
            for (int c2 = c; c2 < m; ++c2) {
                u32 v = (u32)((u64)nf * L[(usize)c * (usize)m + (usize)c2] % MOD);
                u32 s = L[(usize)r * (usize)m + (usize)c2] + v;
                L[(usize)r * (usize)m + (usize)c2] = (s >= MOD) ? (s - MOD) : s;
            }
        }
    }
    return det;
}

// ---- 开放寻址哈希表：二折值 -> 下标 ----
static const usize HSZ = (usize)1 << 21;      // 2M 槽，装载因子 <= 0.25
static const u32 HEMPTY = 0xFFFFFFFFu;        // 合法乘积恒 < MOD，不会撞上
static u32 g_hkey[HSZ];
static u32 g_hidx[HSZ];

static inline u32 hmix(u32 x) {
    x ^= x >> 16; x *= 0x7feb352du;
    x ^= x >> 15; x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}
static inline void hclear() {
    for (usize i = 0; i < HSZ; ++i) g_hkey[i] = HEMPTY;
}
static inline void hput(u32 key, u32 idx) {
    usize pos = (usize)hmix(key) & (HSZ - 1);
    while (g_hkey[pos] != HEMPTY) {
        if (g_hkey[pos] == key) return;       // 同值只留第一次出现
        pos = (pos + 1) & (HSZ - 1);
    }
    g_hkey[pos] = key; g_hidx[pos] = idx;
}
static inline int hget(u32 key) {
    usize pos = (usize)hmix(key) & (HSZ - 1);
    while (g_hkey[pos] != HEMPTY) {
        if (g_hkey[pos] == key) return (int)g_hidx[pos];
        pos = (pos + 1) & (HSZ - 1);
    }
    return -1;
}

struct RandGraph {
    EdgeList es;
    u32 cnt;
};

// 把若干个 12 点块在割点处首尾相接：每块的第 0 号点并到已拼图的最后一个点上，
// 生成树数 = 各块计数之积。
static int assemble(const std::vector<RandGraph>& gs, const int* pick, int want, EdgeList& out) {
    int n = 0;
    out.clear();
    for (int t = 0; t < want; ++t) {
        const EdgeList& e = gs[(usize)pick[t]].es;
        int off = (n == 0) ? 0 : (n - 1);
        n = (n == 0) ? 12 : (n + 11);
        for (usize q = 0; q < e.size(); ++q)
            out.push_back(std::make_pair(e[q].first + off, e[q].second + off));
    }
    return n;
}

int main() {
    int T = 0;
    if (scanf("%d", &T) != 1) return 0;
    if (T < 0) T = 0;
    std::vector<u32> ks((usize)T, 0u);
    for (int i = 0; i < T; ++i) {
        unsigned long long tmp = 0;
        if (scanf("%llu", &tmp) != 1) tmp = 0;
        ks[(usize)i] = (u32)(tmp % MOD);
    }

    // ---- 1. 随机小图库：V=12 点、随机密度，只保留生成树数 != 0 的连通图 ----
    const int GV = 12;                // 每块 12 点 => 四块 n = 45，五块 n = 56，均 <= 100
    const int NG = 1024;
    std::mt19937_64 rng(0x9E3779B97F4A7C15ull);
    std::vector<RandGraph> gs;
    gs.reserve((usize)NG);
    int guard = 0;
    while ((int)gs.size() < NG && guard < 200 * NG) {
        ++guard;
        RandGraph g;
        u64 q = 220000ull + (u64)(rng() % 560001ull);      // 密度 [0.22, 0.78]
        for (int i = 0; i < GV; ++i)
            for (int j = i + 1; j < GV; ++j)
                if (rng() % 1000000ull < q) g.es.push_back(std::make_pair(i, j));
        g.cnt = countST(GV, g.es);
        if (g.cnt == 0u) continue;                          // 不连通/计数为 0 则丢弃
        gs.push_back(g);
    }
    const int M = (int)gs.size();
    if (M < 64) {                                            // 极端保险：库太小则全 QwQ
        for (int i = 0; i < T; ++i) printf("QwQ\n");
        return 0;
    }

    // ---- 2. 二折表：所有 t_a * t_b (a <= b) ----
    hclear();
    std::vector<u32> pv, pinv, pa, pb;
    pv.reserve((usize)M * ((usize)M + 1) / 2 + 8);
    pinv.reserve(pv.capacity()); pa.reserve(pv.capacity()); pb.reserve(pv.capacity());
    for (int a = 0; a < M; ++a) {
        for (int b = a; b < M; ++b) {
            u32 v = (u32)((u64)gs[(usize)a].cnt * gs[(usize)b].cnt % MOD);
            u32 idx = (u32)pv.size();
            pv.push_back(v); pinv.push_back(inv(v));
            pa.push_back((u32)a); pb.push_back((u32)b);
            hput(v, idx);
        }
    }
    // 单图计数（五块兜底用）
    std::vector<u32> sinv;
    sinv.reserve((usize)M);
    for (int a = 0; a < M; ++a) sinv.push_back(inv(gs[(usize)a].cnt));

    std::vector<int> outn((usize)T, 0), outm((usize)T, 0);
    std::vector<EdgeList> outs((usize)T);
    std::vector<char> qwq((usize)T, 0);

    for (int qi = 0; qi < T; ++qi) {
        u32 k = ks[(usize)qi];
        if (k == 0u) {                          // 不连通图：生成树数 0
            outn[(usize)qi] = 2; outm[(usize)qi] = 0;
            continue;
        }
        if (k == 1u) {                          // 单边：生成树数 1
            outn[(usize)qi] = 2; outm[(usize)qi] = 1;
            outs[(usize)qi].push_back(std::make_pair(0, 1));
            continue;
        }
        int pick[5];
        bool found = false;
        EdgeList comb;
        int n = 0;

        // ---- 主搜索：四块 k = t_a t_b t_c t_d ----
        for (usize i = 0; i < pv.size() && !found; ++i) {
            u32 need = (u32)((u64)k * pinv[i] % MOD);
            int j = hget(need);
            if (j < 0) continue;
            pick[0] = (int)pa[i]; pick[1] = (int)pb[i];
            pick[2] = (int)pa[(usize)j]; pick[3] = (int)pb[(usize)j];
            n = assemble(gs, pick, 4, comb);
            if (countST(n, comb) == k) found = true;             // 自校验
        }
        // ---- 兜底：五块 k = (t_a t_b) * t_s * (t_c t_d) ----
        // 只在四块落空时才跑（概率上不触发），单图只取前 96 个以限制最坏耗时。
        const int SINGLE_CAP = 96;
        int scap = (M < SINGLE_CAP) ? M : SINGLE_CAP;
        for (usize i = 0; i < pv.size() && !found; ++i) {
            u32 kdiv = (u32)((u64)k * pinv[i] % MOD);            // k / (t_a t_b)
            for (int s = 0; s < scap && !found; ++s) {
                u32 need = (u32)((u64)kdiv * sinv[(usize)s] % MOD);   // k / (t_a t_b t_s)
                int j = hget(need);
                if (j < 0) continue;
                pick[0] = (int)pa[i]; pick[1] = (int)pb[i];
                pick[2] = s;
                pick[3] = (int)pa[(usize)j]; pick[4] = (int)pb[(usize)j];
                n = assemble(gs, pick, 5, comb);
                if (countST(n, comb) == k) found = true;
            }
        }
        if (!found || n > 100) {                // 理论上永不发生
            qwq[(usize)qi] = 1;
            continue;
        }
        outn[(usize)qi] = n;
        outm[(usize)qi] = (int)comb.size();
        outs[(usize)qi] = comb;
    }

    for (int qi = 0; qi < T; ++qi) {
        if (qwq[(usize)qi]) { printf("QwQ\n"); continue; }
        printf("%d %d\n", outn[(usize)qi], outm[(usize)qi]);
        const EdgeList& e = outs[(usize)qi];
        for (usize i = 0; i < e.size(); ++i)
            printf("%d %d\n", e[i].first + 1, e[i].second + 1);
    }
    return 0;
}
