// UOJ 75 【UR #6】智商锁
// 构造无向简单图（n<=100），使生成树个数 mod 998244353 == k。
//
// 模型：
//   (1) 块分解：连通图的生成树数 = 各块（点双连通分量）生成树数之积；
//       K2 块贡献 1；2-连通块（>=3 点）贡献 >= 3（任取一个环，删环上每条边
//       各得一棵不同生成树 => 计数 >= 环长 >= 3）。故取值集 =
//       {0}(不连通) ∪ {1}(n=1 或树) ∪ {>=3 的整数之积}。=> k=2 必无解，输出 QwQ。
//   (2) 由 (1)：取若干随机小图在割点处拼接，生成树数相乘。故只需把 k 拆成
//       若干个随机图的计数之积 —— 二折 meet-in-the-middle：先存所有
//       (t_a*t_b) 的乘积，再对所有 (t_c*t_d) 查 k/(t_c*t_d)。
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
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

// Matrix-Tree：n 个点（0-based）、无重边无自环的图，返回生成树个数 mod MOD。
// n<=1 时约定为 1（单点空树）。
static u32 countST(int n, const EdgeList& es) {
    if (n <= 1) return 1u;
    std::vector<u32> L((usize)n * n, 0u);
    for (usize i = 0; i < es.size(); ++i) {
        int a = es[i].first, b = es[i].second;
        u32& da = L[(usize)a * n + a]; da += 1u; if (da >= MOD) da -= MOD;
        u32& db = L[(usize)b * n + b]; db += 1u; if (db >= MOD) db -= MOD;
        u32& x = L[(usize)a * n + b]; x = (x == 0u) ? (MOD - 1u) : (x - 1u);
        u32& y = L[(usize)b * n + a]; y = (y == 0u) ? (MOD - 1u) : (y - 1u);
    }
    int m = n - 1;
    u32 det = 1u;
    for (int c = 0; c < m; ++c) {
        int piv = -1;
        for (int r = c; r < m; ++r) if (L[(usize)r * n + c]) { piv = r; break; }
        if (piv < 0) return 0u;
        if (piv != c) {
            for (int c2 = 0; c2 < m; ++c2)
                std::swap(L[(usize)piv * n + c2], L[(usize)c * n + c2]);
            det = (det == 0u) ? 0u : (MOD - det);
        }
        u32 pv = L[(usize)c * n + c];
        det = (u32)((u64)det * pv % MOD);
        u32 ip = inv(pv);
        for (int r = c + 1; r < m; ++r) {
            u32 f = (u32)((u64)L[(usize)r * n + c] * ip % MOD);
            if (!f) continue;
            u32 nf = MOD - f;
            for (int c2 = c; c2 < m; ++c2) {
                u32 v = (u32)((u64)nf * L[(usize)c * n + c2] % MOD);
                u32 s = L[(usize)r * n + c2] + v;
                L[(usize)r * n + c2] = (s >= MOD) ? (s - MOD) : s;
            }
        }
    }
    return det;
}

// ---- 小型开放寻址哈希表：key -> 下标 ----
static const usize HSZ = (usize)1 << 21;          // 2M 槽，装载因子 <= 0.25
static const u32 HEMPTY = 0xFFFFFFFFu;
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
        if (g_hkey[pos] == key) return;           // 只保留首次出现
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

int main() {
    int T = 0;
    if (scanf("%d", &T) != 1) return 0;
    std::vector<u32> ks((usize)T, 0u);
    for (int i = 0; i < T; ++i) {
        unsigned long long tmp = 0;
        if (scanf("%llu", &tmp) != 1) tmp = 0;
        ks[(usize)i] = (u32)tmp;
    }

    // ---- 1. 造随机小图（V 点，随机密度），只保留生成树数 != 0 的 ----
    const int GV = 12;               // 每块点数  => 4 块拼接 n = 4*12-3 = 45 <= 100
    const int NG = 1024;             // 随机图个数
    std::mt19937_64 rng(0x9E3779B97F4A7C15ull);
    std::vector<RandGraph> gs;
    gs.reserve((usize)NG);
    int guard = 0;
    while ((int)gs.size() < NG && guard < 200 * NG) {
        ++guard;
        RandGraph g;
        // 密度在 [0.22, 0.78] 之间随机，保证多样性
        u64 q = 220000ull + (u64)(rng() % 560001ull);   // 分母 1e6
        for (int i = 0; i < GV; ++i)
            for (int j = i + 1; j < GV; ++j)
                if (rng() % 1000000ull < q) g.es.push_back(std::make_pair(i, j));
        g.cnt = countST(GV, g.es);
        if (g.cnt == 0u) continue;                       // 不连通则丢弃（重抽）
        gs.push_back(g);
    }
    const int M = (int)gs.size();
    assert(M >= 256);
    for (int i = 0; i < M; ++i) assert(gs[(usize)i].cnt != 0u);

    // ---- 2. 二折表：所有 t_a * t_b（a<=b），存 value 与逆元 ----
    hclear();
    std::vector<u32> pv, pinv;
    std::vector<u32> pa, pb;
    {
        usize cap = (usize)M * ((usize)M + 1) / 2 + 8;
        pv.reserve(cap); pinv.reserve(cap); pa.reserve(cap); pb.reserve(cap);
    }
    for (int a = 0; a < M; ++a) {
        for (int b = a; b < M; ++b) {
            u32 v = (u32)((u64)gs[(usize)a].cnt * gs[(usize)b].cnt % MOD);
            u32 idx = (u32)pv.size();
            pv.push_back(v); pinv.push_back(inv(v));
            pa.push_back((u32)a); pb.push_back((u32)b);
            hput(v, idx);
        }
    }

    // ---- 3. 逐查询 ----
    std::vector<int> pick;   // 4 个图的编号
    std::vector<int> outn, outm;
    std::vector<EdgeList> outs;
    outn.reserve((usize)T); outm.reserve((usize)T); outs.reserve((usize)T);
    std::vector<char> qwq((usize)T, 0);

    for (int qi = 0; qi < T; ++qi) {
        u32 k = ks[(usize)qi];
        if (k == 2u) {                        // 块分解 => 无解
            qwq[(usize)qi] = 1;
            outn.push_back(0); outm.push_back(0); outs.push_back(EdgeList());
            continue;
        }
        if (k == 0u) {                        // 不连通图，生成树数 = 0
            EdgeList e;
            outn.push_back(2); outm.push_back(0); outs.push_back(e);
            continue;
        }
        if (k == 1u) {                        // 单边（或单点）生成树数 = 1
            EdgeList e; e.push_back(std::make_pair(0, 1));
            outn.push_back(2); outm.push_back(1); outs.push_back(e);
            continue;
        }
        // k >= 3：找 (a,b),(c,d) 使 t_a t_b t_c t_d == k
        bool found = false;
        int ia = -1, ib = -1, ic = -1, id = -1;
        usize tot = pv.size();
        for (usize i = 0; i < tot; ++i) {
            u32 need = (u32)((u64)k * pinv[i] % MOD);     // 需要 t_c t_d == need
            int j = hget(need);
            if (j >= 0) {
                ia = (int)pa[i]; ib = (int)pb[i];
                ic = (int)pa[(usize)j]; id = (int)pb[(usize)j];
                found = true;
                break;
            }
        }
        if (!found) {                         // 概率上不会发生（p 极小）；留保险
            qwq[(usize)qi] = 1;
            outn.push_back(0); outm.push_back(0); outs.push_back(EdgeList());
            continue;
        }
        pick.clear();
        pick.push_back(ia); pick.push_back(ib); pick.push_back(ic); pick.push_back(id);
        // 拼接：每个新块把第 0 号点并到已拼图的最后一点 => 割点，计数相乘
        EdgeList comb;
        int n = 0;
        for (usize t = 0; t < pick.size(); ++t) {
            const EdgeList& e = gs[(usize)pick[t]].es;
            int off = (n == 0) ? 0 : (n - 1);
            n = (n == 0) ? GV : (n + GV - 1);
            for (usize q = 0; q < e.size(); ++q)
                comb.push_back(std::make_pair(e[q].first + off, e[q].second + off));
        }
        if (n > 100) {                        // 理论不会发生，硬保险
            qwq[(usize)qi] = 1;
            outn.push_back(0); outm.push_back(0); outs.push_back(EdgeList());
            continue;
        }
        outn.push_back(n);
        outm.push_back((int)comb.size());
        outs.push_back(comb);
    }

    // ---- 4. 输出 ----
    for (int qi = 0; qi < T; ++qi) {
        if (qwq[(usize)qi]) { printf("QwQ\n"); continue; }
        printf("%d %d\n", outn[(usize)qi], outm[(usize)qi]);
        const EdgeList& e = outs[(usize)qi];
        for (usize i = 0; i < e.size(); ++i)
            printf("%d %d\n", e[i].first + 1, e[i].second + 1);
    }
    return 0;
}
