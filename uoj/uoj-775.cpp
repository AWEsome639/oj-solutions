// UOJ #775 【CSP-S 2022】星战
// 结论：答案是 YES 当且仅当所有据点出度恰好为 1。
//   (连续穿梭 iff 该点恰有 1 条可用出边；而所有出度都为 1 时每个点沿唯一出边走必入环，
//    故无限次穿梭自动满足。)
// 实现：exact 维护活边总数 S；用两路独立随机权值维护 H_k = sum_v Rs_k[v] = sum_u r_k[u]*deg[u]，
//      若所有 deg==1 则 H_k == sum_u r_k[u]。每次操作 O(1)（整点摧毁/修复用每点的
//      aliveIn / Rs 聚合量整体赋值，避免遍历入边）。
// 标准 IO，有 main。

#include <cstdio>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <chrono>

typedef unsigned long long u64;

static u64 splitmix(u64 &x) {
    u64 z = (x += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

// ---------- 快速读入 ----------
static std::vector<char> ibuf;
static size_t ipos = 0, ilen = 0;
static bool irefill() {
    ilen = fread(ibuf.data(), 1, ibuf.size(), stdin);
    ipos = 0;
    return ilen > 0;
}
static inline int readInt() {
    int c;
    for (;;) {
        if (ipos >= ilen) { if (!irefill()) return -1; }
        c = (unsigned char)ibuf[ipos];
        if (c > ' ') break;                 // 跳过空白
        ++ipos;
    }
    int x = 0;
    for (;;) {
        if (ipos >= ilen) { if (!irefill()) return x; }   // 数字跨缓冲区边界时续读
        c = (unsigned char)ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

int main() {
    ibuf.resize(1 << 22);
    u64 seedS = (u64)std::chrono::steady_clock::now().time_since_epoch().count();
    u64 s1 = seedS ^ 0x5bf03635f4d9d2a1ULL, s2 = seedS ^ 0xc2b2ae3d27d4eb4fULL;

    int n = readInt(), m = readInt();
    if (n < 0) return 0;
    ++n;                                   // 1-based

    std::vector<u64> r1(n), r2(n);         // 每点随机权值
    std::vector<int> indeg(n, 0);          // 静态入度
    std::vector<int> aliveIn(n, 0);        // 当前活入边数
    std::vector<u64> Rs1(n, 0), Rs2(n, 0); // 活入边的源点权值和
    for (int u = 1; u < n; ++u) { r1[u] = splitmix(s1); r2[u] = splitmix(s2); }

    // 全局量
    long long S = 0;                       // 活边总数
    u64 R1 = 0, R2 = 0;                    // sum_u r_k[u]
    for (int u = 1; u < n; ++u) { R1 += r1[u]; R2 += r2[u]; }

    std::vector<int> eu(m), ev(m);
    for (int i = 0; i < m; ++i) {
        int u = readInt(), v = readInt();
        eu[i] = u; ev[i] = v;
        ++indeg[v];
        ++aliveIn[v];
        Rs1[v] += r1[u];
        Rs2[v] += r2[u];
    }
    // 初始全活：H_k = sum_u r_k[u]*outdeg[u] = sum_v Rs_k[v]
    u64 H1 = 0, H2 = 0;
    for (int v = 1; v < n; ++v) { H1 += Rs1[v]; H2 += Rs2[v]; }
    S = m;
    std::vector<u64> totR1(n, 0), totR2(n, 0);
    for (int i = 0; i < m; ++i) { totR1[ev[i]] += r1[eu[i]]; totR2[ev[i]] += r2[eu[i]]; }

    int q = readInt();
    std::vector<char> obuf;
    obuf.reserve((size_t)q * 4 + 8);
    for (int qi = 0; qi < q; ++qi) {
        int t = readInt();
        if (t == 1) {                       // 摧毁虫洞 u->v（保证存在且未摧毁）
            int u = readInt(), v = readInt();
            --S; --aliveIn[v];
            Rs1[v] -= r1[u]; Rs2[v] -= r2[u];
            H1 -= r1[u];     H2 -= r2[u];
        } else if (t == 3) {                // 修复虫洞 u->v（保证存在且被摧毁）
            int u = readInt(), v = readInt();
            ++S; ++aliveIn[v];
            Rs1[v] += r1[u]; Rs2[v] += r2[u];
            H1 += r1[u];     H2 += r2[u];
        } else if (t == 2) {                // 摧毁据点 u：所有活入边一起死
            int u = readInt();
            if (aliveIn[u] > 0) {
                S -= aliveIn[u];
                H1 -= Rs1[u]; H2 -= Rs2[u];
                aliveIn[u] = 0; Rs1[u] = 0; Rs2[u] = 0;
            }
        } else {                            // t==4 修复据点 u：所有死入边一起活
            int u = readInt();
            if (aliveIn[u] < indeg[u]) {
                S += indeg[u] - aliveIn[u];
                H1 += totR1[u] - Rs1[u];
                H2 += totR2[u] - Rs2[u];
                aliveIn[u] = indeg[u];
                Rs1[u] = totR1[u]; Rs2[u] = totR2[u];
            }
        }
        bool ok = (S == (long long)(n - 1)) && (H1 == R1) && (H2 == R2);
        if (ok) { obuf.push_back('Y'); obuf.push_back('E'); obuf.push_back('S'); }
        else    { obuf.push_back('N'); obuf.push_back('O'); }
        obuf.push_back('\n');
    }
    fwrite(obuf.data(), 1, obuf.size(), stdout);
    return 0;
}
