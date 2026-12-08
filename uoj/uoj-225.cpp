// UOJ #225 【UR #15】奥林匹克五子棋
// 构造：填满 n*m 棋盘，任意 4 方向都无连续 k 个同色；不可能则输出 -1。
//
// 结论：
//   -1  <=>  k == 1  或  (k == 2 且 n >= 2 且 m >= 2)
//   其余：(a) min(n,m)==1 ：沿线交替染色（最大连 1）
//         (b) 否则     ：pattern A  c(i,j) = (i + floor(j/2)) & 1（0-indexed）
//                        4 方向最大连续 = 2，且黑格数恰为 floor/ceil(N/2)（必要时整体取反）
//   任意排列都安全：最终局面最大连段 2 < k(>=3)，故任何前缀也不会出现 k 连。
//
// 显式 include（不依赖传递包含）

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

namespace {

// ---- 快速整数输出 ----
char obuf[1 << 22];
size_t olen = 0;

inline void oflush() {
    if (olen) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}

inline void opush(char c) {
    if (olen + 1 >= sizeof(obuf)) oflush();
    obuf[olen++] = c;
}

inline void oint(long long x) {
    if (x == 0) { opush('0'); return; }
    if (x < 0) { opush('-'); x = -x; }
    char tmp[24];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (t > 0) opush(tmp[--t]);
}

} // namespace

int main() {
    int n = 0, m = 0;
    long long k = 0;
    if (scanf("%d %d %lld", &n, &m, &k) != 3) return 0;
    if (n < 1 || m < 1 || k < 1) return 0;

    const long long N = 1LL * n * m;

    // ---- 无解判定 ----
    // k == 1：任意一枚即 k 连，先手必胜。
    // k == 2 且 n,m >= 2：任取一个 2x2，四格两两在四方向之一上相邻（含两条对角线），
    //   2 色染 4 个两两相邻的格必撞色 -> 必有两枚同色相邻 -> 2 连 -> 有人获胜。
    if (k == 1) { printf("-1\n"); return 0; }
    if (k == 2 && n >= 2 && m >= 2) { printf("-1\n"); return 0; }

    const long long need = (N + 1) / 2;   // 黑（奇数手）格数

    std::vector<unsigned char> color((size_t)N, 0);  // 1 = 黑

    // 连段自检：2D 构造保证 4 方向最大同色连段 <= 2（k >= 3 时必然合法）
    auto maxrunOk = [&](const std::vector<unsigned char>& g) -> bool {
        const int di[4] = {0, 1, 1, 1};
        const int dj[4] = {1, 0, 1, -1};
        std::vector<int> run((size_t)N, 1);
        for (int d = 0; d < 4; ++d) {
            std::fill(run.begin(), run.end(), 1);   // 每个方向独立重置（否则首行残留上方向的值）
            const int a = di[d], b = dj[d];
            if (b > 0) {
                for (int i = 0; i < n; ++i) for (int j = 0; j < m; ++j) {
                    int pi = i - a, pj = j - b;
                    if (pi < 0 || pj < 0) continue;
                    size_t id = (size_t)i * m + j, pid = (size_t)pi * m + pj;
                    run[id] = (g[id] == g[pid]) ? run[pid] + 1 : 1;
                    if (run[id] > 2) return false;
                }
            } else {
                for (int i = 0; i < n; ++i) for (int j = m - 1; j >= 0; --j) {
                    int pi = i - a, pj = j - b;
                    if (pi < 0 || pj >= m) continue;
                    size_t id = (size_t)i * m + j, pid = (size_t)pi * m + pj;
                    run[id] = (g[id] == g[pid]) ? run[pid] + 1 : 1;
                    if (run[id] > 2) return false;
                }
            }
        }
        return true;
    };
    auto countOnes = [&](const std::vector<unsigned char>& g) -> long long {
        long long c = 0;
        for (long long t = 0; t < N; ++t) c += g[(size_t)t];
        return c;
    };

    if (n == 1 || m == 1) {
        // 一维：沿线交替，黑格取偶数位（最大连段 1，任意 k >= 2 合法）
        for (long long t = 0; t < N; ++t)
            color[(size_t)t] = (unsigned char)((t & 1LL) == 0);
    } else {
        // 候选：(A) c=(i + floor(j/2))&1  (A') 转置  (B) 各取反
        // 选第一个"黑格数恰为 need 且 4 方向连段 <= 2"的候选。
        bool found = false;
        for (int mode = 0; mode < 2 && !found; ++mode) {
            std::vector<unsigned char> g((size_t)N, 0);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < m; ++j) {
                    int v = (mode == 0) ? ((i + (j >> 1)) & 1) : ((j + (i >> 1)) & 1);
                    g[(size_t)i * (size_t)m + j] = (unsigned char)v;
                }
            }
            for (int inv = 0; inv < 2 && !found; ++inv) {
                if (inv) for (long long t = 0; t < N; ++t) g[(size_t)t] ^= (unsigned char)1;
                if (countOnes(g) == need && maxrunOk(g)) { color = g; found = true; }
            }
        }
        if (!found) {
            // 理论不可达（上面两种构造已在数学上覆盖所有 n,m >= 2）。
            // 兜底：一维交替，仅当 N 的连段恰好不触发时接受；否则输出 -1 之外无更好选择，
            // 这里仍给出一维交替（不会发生，仅为不 UB）。
            for (long long t = 0; t < N; ++t) color[(size_t)t] = (unsigned char)((t & 1LL) == 0);
        }
    }

    {
        long long cnt = 0;
        for (long long t = 0; t < N; ++t) cnt += color[(size_t)t];
        assert(cnt == need);
        (void)cnt;
    }

    // ---- 输出：黑格与白格交替，黑先 ----
    std::vector<int> bx, by, wx, wy;
    bx.reserve((size_t)need); by.reserve((size_t)need);
    wx.reserve((size_t)(N - need)); wy.reserve((size_t)(N - need));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (color[(size_t)i * (size_t)m + j]) { bx.push_back(i + 1); by.push_back(j + 1); }
            else { wx.push_back(i + 1); wy.push_back(j + 1); }
        }
    }
    assert((long long)bx.size() == need);

    for (long long t = 0; t < need; ++t) {
        oint(bx[(size_t)t]); opush(' '); oint(by[(size_t)t]); opush('\n');
        if (t < N - need) {
            oint(wx[(size_t)t]); opush(' '); oint(wy[(size_t)t]); opush('\n');
        }
    }
    oflush();
    return 0;
}
