// UOJ #138 【UER #3】开学前的涂鸦
// 题意：n 个点的树 + k 条额外边（k<=10），求删边方案数使图仍连通（模 998244353）。
//
// 模型：答案 = 连通生成子图个数 N(G)。
// 取原树 T 为生成树的“基准”，对第 i 条额外边 e_i 记其基本环 C_i，
// 矩阵 A = [I_k | C]，行 i 为 C_i 中边的 01 指示（额外边列是单位阵）。
// 结论（cographic matroid / Tutte T(1,2)=T*(2,1)）：一个边集 R 满足
//   G - R 仍连通  <=>  A 中 R 对应的列在 GF(2) 上线性无关。
// 于是答案 = 矩阵 A 的列向量集合的“加权无关子集”计数（每个不同向量 v 出现 c_v 次，
// 选它时贡献 c_v 种选法；两个相同向量不能同选）。
// 列向量只有两类：k 个单位向量（额外边）与 n-1 个树边向量（该边被哪些基本环覆盖）。
// 树边向量只有 O(k) 种不同取值，按多重度合并后至多约 4k+... 种列，秩 k<=10。
// 用“张成空间（RREF 规范形）”做状态压缩 DP 即可。
//
// 复杂度：O(n + 2^k 状态相关的 DP)，k=10 时状态经验上 < 1e6。

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <utility>

static const unsigned MOD = 998244353u;

// ---------- 读入全部 stdin ----------
static std::vector<char> g_buf;
static size_t g_pos = 0, g_len = 0;

static void readAllStdin() {
    char tmp[1 << 16];
    size_t got;
    while ((got = fread(tmp, 1, sizeof(tmp), stdin)) > 0) {
        g_buf.insert(g_buf.end(), tmp, tmp + got);
    }
    g_len = g_buf.size();
    g_pos = 0;
}
static inline unsigned long long nextInt() {
    while (g_pos < g_len) {
        char c = g_buf[g_pos];
        if (c == '-' || (c >= '0' && c <= '9')) break;
        ++g_pos;
    }
    bool neg = false;
    if (g_pos < g_len && g_buf[g_pos] == '-') { neg = true; ++g_pos; }
    unsigned long long v = 0;
    while (g_pos < g_len) {
        char c = g_buf[g_pos];
        if (c < '0' || c > '9') break;
        v = v * 10 + (unsigned long long)(c - '0');
        ++g_pos;
    }
    return neg ? (unsigned long long)(-(long long)v) : v;
}

// ---------- 128 位 key ----------
struct Hash128 {
    size_t operator()(const unsigned __int128 &x) const noexcept {
        unsigned long long lo = (unsigned long long)x;
        unsigned long long hi = (unsigned long long)(x >> 64);
        // splitmix-ish
        lo ^= hi + 0x9e3779b97f4a7c15ULL + (lo << 6) + (lo >> 2);
        lo ^= 0xbf58476d1ce4e5b9ULL;
        lo ^= lo >> 31;
        return (size_t)(lo ^ (hi + 0x94d049bb133111ebULL));
    }
};

// kk: 环境维数 (<=10)，列向量 < 2^kk。
// 状态 = 规范 RREF 基：b[p] 为以 p 为最高位的基向量（0 表示该位不是主元位），
// 且所有其它 b[q] 在 p 位的系数为 0。key 按 kk 个 kk 位字段打包。
static inline unsigned __int128 encodeBasis(const uint32_t *b, int kk) {
    unsigned __int128 key = 0;
    for (int p = 0; p < kk; ++p) {
        key |= (unsigned __int128)b[p] << (kk * p);
    }
    return key;
}

// 返回 true 表示 v 与当前基线性无关，并把新基写入 outBasis（未编码）；
// 返回 false 表示 v 落在张成空间里。
static inline bool tryInsert(const uint32_t *b, int kk, uint32_t v, uint32_t *outBasis) {
    for (int p = kk - 1; p >= 0; --p) {
        if (((v >> p) & 1u) && b[p]) {
            v ^= b[p];
        }
    }
    for (int p = 0; p < kk; ++p) outBasis[p] = b[p];
    if (v == 0) return false;
    int piv = 31 - __builtin_clz(v);
    outBasis[piv] = v;
    for (int q = 0; q < kk; ++q) {
        if (q != piv && (outBasis[q] >> piv) & 1u) {
            outBasis[q] ^= v;
        }
    }
    return true;
}

// 对一组列（向量 + 出现次数）计算加权无关子集数。
static unsigned countIndependent(const std::vector<std::pair<uint32_t, unsigned>> &cols, int kk) {
    // 空矩阵 / 只有零向量时直接 1（零向量永远不能选）
    std::vector<std::pair<uint32_t, unsigned>> real;
    for (auto &c : cols) {
        if (c.first != 0) real.push_back(c);
    }
    if (real.empty()) return 1u;

    std::unordered_map<unsigned __int128, unsigned, Hash128> dp;
    dp.reserve(1024);
    dp.emplace((unsigned __int128)0, 1u);

    std::unordered_map<unsigned __int128, unsigned, Hash128> ndp;
    uint32_t b[10], nb[10];

    for (auto &col : real) {
        uint32_t v = col.first;
        unsigned long long w = col.second % MOD;

        ndp.clear();
        ndp.reserve(dp.size() * 2 + 16);

        for (auto &entry : dp) {
            unsigned __int128 key = entry.first;
            unsigned val = entry.second;
            // 不选该列
            unsigned &slot0 = ndp[key];
            slot0 += val;
            if (slot0 >= MOD) slot0 -= MOD;

            // 选该列（乘以多重度）
            for (int p = 0; p < kk; ++p) b[p] = (uint32_t)((key >> (kk * p)) & (uint32_t)((1u << kk) - 1u));
            if (tryInsert(b, kk, v, nb)) {
                unsigned __int128 nk = encodeBasis(nb, kk);
                unsigned add = (unsigned)((unsigned long long)val * w % MOD);
                unsigned &slot1 = ndp[nk];
                slot1 += add;
                if (slot1 >= MOD) slot1 -= MOD;
            }
        }
        dp.swap(ndp);
    }

    unsigned ans = 0;
    for (auto &entry : dp) {
        ans += entry.second;
        if (ans >= MOD) ans -= MOD;
    }
    return ans;
}

// ---------- DSU ----------
static std::vector<int> uf;
static int findRoot(int x) {
    while (uf[x] != x) { uf[x] = uf[uf[x]]; x = uf[x]; }
    return x;
}
static void unite(int a, int b) {
    a = findRoot(a); b = findRoot(b);
    if (a != b) uf[a] = b;
}

int main() {
    readAllStdin();

    unsigned long long n64 = nextInt();
    int k = (int)nextInt();
    if (n64 > 100000ULL) {
        // 题目保证 n <= 1e5；超限直接失败（不静默截断）
        fprintf(stderr, "n out of range: %llu\n", (unsigned long long)n64);
        abort();
    }
    if (k < 0 || k > 10) {
        // 题目子任务保证 k <= 10；超出即状态压缩会越界，直接失败（不静默截断）
        fprintf(stderr, "k out of range: %d\n", k);
        abort();
    }
    int n = (int)n64;

    // 树边
    std::vector<int> eu(n > 1 ? n - 1 : 0), ev(n > 1 ? n - 1 : 0);
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < n - 1; ++i) {
        int a = (int)nextInt() - 1;
        int b = (int)nextInt() - 1;
        if (a < 0 || a >= n || b < 0 || b >= n) { fprintf(stderr, "vertex out of range\n"); abort(); }
        eu[i] = a; ev[i] = b;
        adj[a].push_back(i);
        adj[b].push_back(i);
    }
    // 额外边
    std::vector<int> cu(k), cv(k);
    for (int i = 0; i < k; ++i) {
        int a = (int)nextInt() - 1;
        int b = (int)nextInt() - 1;
        if (a < 0 || a >= n || b < 0 || b >= n || a == b) { fprintf(stderr, "extra edge invalid\n"); abort(); }
        cu[i] = a; cv[i] = b;
    }

    if (n == 1) { puts("1"); return 0; }

    // 根树，迭代序
    std::vector<int> parent(n, -1), parEdge(n, -1), order;
    order.reserve(n);
    order.push_back(0);
    parent[0] = 0;
    std::vector<int> stk;
    stk.reserve(n);
    stk.push_back(0);
    while (!stk.empty()) {
        int x = stk.back(); stk.pop_back();
        for (int eid : adj[x]) {
            int y = (eu[eid] == x) ? ev[eid] : eu[eid];
            if (parent[y] == -1) {
                parent[y] = x;
                parEdge[y] = eid;
                order.push_back(y);
                stk.push_back(y);
            }
        }
    }
    if ((int)order.size() != n) { fprintf(stderr, "tree not connected\n"); abort(); }

    // diff[v] = 以 v 为端点的额外边位集
    std::vector<uint32_t> diff(n, 0), acc(n, 0);
    for (int i = 0; i < k; ++i) {
        diff[cu[i]] ^= (uint32_t)(1u << i);
        diff[cv[i]] ^= (uint32_t)(1u << i);
    }
    // 子树异或
    for (int i = n - 1; i >= 0; --i) {
        int x = order[i];
        acc[x] ^= diff[x];
        if (x != 0 && parent[x] != x) acc[parent[x]] ^= acc[x];
    }

    // 树边向量：边 (parent[y], y) 的向量 = acc[y]
    std::vector<uint32_t> treeVec(n - 1, 0);
    for (int y = 1; y < n; ++y) {
        int eid = parEdge[y];
        if (eid < 0) { fprintf(stderr, "bad parent edge\n"); abort(); }
        treeVec[eid] = acc[y];
    }

    // —— 按额外边的连通块分解（matroid 直和）——
    uf.resize(k);
    for (int i = 0; i < k; ++i) uf[i] = i;
    for (int i = 0; i < n - 1; ++i) {
        uint32_t v = treeVec[i];
        int base = -1;
        for (int b = 0; b < k; ++b) {
            if ((v >> b) & 1u) {
                if (base < 0) base = b; else unite(base, b);
            }
        }
    }
    // 收集分量
    std::vector<int> compId(k, -1);
    std::vector<std::vector<int>> comps;
    for (int i = 0; i < k; ++i) {
        int r = findRoot(i);
        // find or create
        int id = -1;
        for (int c = 0; c < (int)comps.size(); ++c) {
            if (findRoot(comps[c][0]) == r) { id = c; break; }
        }
        if (id < 0) { comps.push_back(std::vector<int>()); id = (int)comps.size() - 1; }
        comps[id].push_back(i);
        compId[i] = id;
    }

    unsigned long long answer = 1;
    std::vector<uint32_t> cnt(1u << (k > 0 ? k : 1), 0);
    for (int c = 0; c < (int)comps.size(); ++c) {
        int kk = (int)comps[c].size();
        // 位重映射
        std::vector<int> pos(k, -1);
        for (int j = 0; j < kk; ++j) pos[comps[c][j]] = j;
        // 收集列：树边向量（限制到本分量） + 单位向量
        std::vector<uint32_t> vals;
        vals.reserve((size_t)n + kk);
        for (int i = 0; i < n - 1; ++i) {
            uint32_t v = treeVec[i];
            if (v == 0) continue;
            int b0 = __builtin_ctz(v);
            if (pos[b0] < 0) continue;   // 该向量属于别的分量
            uint32_t w = 0;
            for (int b = 0; b < k; ++b) {
                if ((v >> b) & 1u) {
                    if (pos[b] < 0) { fprintf(stderr, "matroid decomposition broken\n"); abort(); }
                    w |= (uint32_t)(1u << pos[b]);
                }
            }
            if (w) vals.push_back(w);
        }
        for (int j = 0; j < kk; ++j) vals.push_back((uint32_t)(1u << j));

        std::sort(vals.begin(), vals.end());
        std::vector<std::pair<uint32_t, unsigned>> cols;
        for (size_t i = 0; i < vals.size();) {
            size_t j = i;
            while (j < vals.size() && vals[j] == vals[i]) ++j;
            unsigned long long mult = (unsigned long long)(j - i) % MOD;
            cols.push_back(std::make_pair(vals[i], (unsigned)mult));
            i = j;
        }
        unsigned sub = countIndependent(cols, kk);
        answer = answer * (unsigned long long)sub % MOD;
    }

    printf("%llu\n", (unsigned long long)(answer % MOD));
    return 0;
}
