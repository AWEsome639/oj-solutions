// UOJ #153 【UR #10】世界线
#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
// 交互题（函数式）：worldline.h + grader 提供 new_round/next_step/addedge/query
//
// 模型（详见 uoj-153.md）：
//   一轮实验 = 选定位置集合的一个划分 G。addedge 只在第一阶段把同一块内的位置连起来，
//   于是库中 2n 点图连通块 = { A(G_i) } 这些“值块”。第二阶段 query(u,v) 恰好判定
//   A^{-1}(u) 与 A^{-1}(v) 是否同块，所以一轮实验的全部信息 = 值域 [n] 上的一个
//   *无标号* 划分。两轮 = 两个无标号划分。
//
//   设计：位置 p 有唯一个“格” (i,j)，i=G 块号、j=H 块号；|G_i ∩ H_j| <= 1（正交）。
//   第一轮 G 块大小互不相同 ⇒ 值块按大小与 G 块唯一配对，得 B_i = A(G_i)。
//   第二轮 H 块列模式互不相同 ⇒ 值块按“与各 B_i 的交”模式唯一配对，得 C_j = A(H_j)。
//   于是 A(p) = B_i ∩ C_j 中唯一元素。两划分都无标号歧义 ⇒ A 被唯一确定。
//
//   n 不可判定（无论怎么实验都不能唯一确定 A）时返回 0。上一版误以为 {2,4,5,7,8} 全部
//   不可判定（穷举器把“可判定”误判成“两轮块都能各自认出”这个更强的条件）；真正判据是
//   “格矩阵只被 (id,id) 保持”，据此只有 n=2 无解。n<=8 用 §solveTiny 穷举，n>=9 用构造。
#include "worldline.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

typedef unsigned long long u64;

inline u64 nextRand(u64 &s) {
    s ^= s << 7;
    s ^= s >> 9;
    return s;
}

struct Design {
    int n;
    int m;                       // G 块数（行）
    int M;                       // H 块数（列）
    std::vector<int> sz;         // sz[i] = |G_i|，严格递减
    std::vector<std::vector<int> > colRows;  // colRows[j] = 该列含有的行（升序）
};

// 计数（本地判超限用）
long long gQuery = 0, gAddedge = 0;
const long long LIMIT = 2000000;

inline void myAddedge(int u, int v) {
    if (++gAddedge > LIMIT) abort();
    addedge(u, v);
}
inline int myQuery(int u, int v) {
    if (++gQuery > LIMIT) abort();
    return query(u, v);
}

// ---------- 设计构造 ----------
// 给定 size 集合（严格递减、和 = n、均 <= M），尝试随机排布出 M 个两两不同的列模式。
bool tryPatterns(const std::vector<int> &sz, int m, int M, u64 &seed, Design &out) {
    if ((int)sz.size() != m) return false;
    for (int i = 0; i + 1 < m; ++i)
        if (sz[i] <= sz[i + 1]) return false;
    std::vector<std::vector<int> > col(M);
    std::vector<int> perm(M);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < M; ++j) perm[j] = j;
        int k = sz[i];
        if (k > M) return false;
        for (int t = 0; t < k; ++t) {
            int p = t + (int)(nextRand(seed) % (u64)(M - t));
            std::swap(perm[t], perm[p]);
        }
        for (int t = 0; t < k; ++t) col[perm[t]].push_back(i);
    }
    for (int j = 0; j < M; ++j)
        if (col[j].empty()) return false;
    std::vector<int> ord(M);
    for (int j = 0; j < M; ++j) ord[j] = j;
    std::sort(ord.begin(), ord.end(),
              [&col](int a, int b) { return col[a] < col[b]; });
    for (int t = 0; t + 1 < M; ++t)
        if (col[ord[t]] == col[ord[t + 1]]) return false;

    out.n = 0;
    out.m = m;
    out.M = M;
    out.sz = sz;
    out.colRows = col;
    return true;
}

// 生成一组合法 size：m 个严格递减正整数、和 = n、均 <= M。失败返回 false。
bool genSizes(int n, int m, int M, u64 &seed, std::vector<int> &sz) {
    long long lo = (long long)m * (m + 1) / 2;
    long long hi = (long long)m * M - (long long)m * (m - 1) / 2;
    if (n < lo || n > hi) return false;
    sz.assign(m, 0);
    for (int i = 0; i < m; ++i) sz[i] = i + 1;      // 升序 1..m
    long long r = n - lo;
    std::vector<char> used(M + 2, 0);
    for (int i = 0; i < m; ++i) used[sz[i]] = 1;
    int guard = 0;
    while (r > 0 && guard < 400000) {
        ++guard;
        int i = (int)(nextRand(seed) % (u64)m);
        int v = sz[i] + 1;
        if (v > M || used[v]) continue;
        used[sz[i]] = 0;
        sz[i] = v;
        used[v] = 1;
        --r;
    }
    if (r != 0) return false;
    std::sort(sz.begin(), sz.end(), std::greater<int>());
    return true;
}

bool buildDesign(int n, Design &out) {
    if (n <= 0) return false;
    int mmax = 1;
    while ((long long)(mmax + 1) * (mmax + 2) / 2 <= n) ++mmax;   // m(m+1)/2 <= n
    u64 seed = 0x9E3779B97F4A7C15ULL ^ ((u64)n * 1000003ULL);
    std::vector<std::pair<int, int> > cand;
    for (int m = std::max(1, mmax - 3); m <= mmax + 2; ++m) {
        if (m > 2000) break;
        long long need = (long long)n + (long long)m * (m - 1) / 2;
        int mMin = (int)((need + m - 1) / m);
        if (mMin < m) mMin = m;
        for (int M = mMin; M <= mMin + 3; ++M) {
            if (M > 2000) break;
            if (m < 40 && (1LL << m) <= M) continue;    // 模式数不够
            cand.push_back(std::make_pair(m, M));
        }
    }
    std::stable_sort(cand.begin(), cand.end(),
                     [](const std::pair<int, int> &a, const std::pair<int, int> &b) {
                         return a.first + a.second < b.first + b.second;
                     });
    for (size_t c = 0; c < cand.size(); ++c) {
        int m = cand[c].first, M = cand[c].second;
        for (int szTry = 0; szTry < 12; ++szTry) {
            std::vector<int> sz;
            if (!genSizes(n, m, M, seed, sz)) continue;
            for (int att = 0; att < 120; ++att) {
                Design d;
                if (tryPatterns(sz, m, M, seed, d)) {
                    d.n = n;
                    out = d;
                    return true;
                }
            }
        }
    }
    return false;
}

// ---------- 小 n：穷举 0/1 格矩阵 ----------
// 上一版把“可判定”判成“两轮块能按 size / 列模式各自认出”，这一条是充分不必要条件。
// 正确判据：设格矩阵 c（m 行 × M 列，c[i][j] = |G_i ∩ H_j| ∈ {0,1}，sum = n）。
// 两次观测 = 值域上两个无标号划分，A 的解集 = Aut(G) ∩ Aut(H)，
//   |Aut| = Σ_{(σ,τ) : c[σ(i)][τ(j)] = c[i][j]} Π c_ij! ，
// 所以 A 唯一 ⟺ c 是 0/1 且只有 (σ,τ) = (id,id) 保持 c。
// 这比“都能认出”宽松：n=4/5 用 3×3（行和 2,1,1 / 2,2,1）即可，n=7/8 用 3×4。
// 只有 n=2 无解（1×2、2×1、2×2 的任何 0/1 矩阵都有非平凡自同构）⇒ 必须返回 0。
struct TinyDesign {
    int m, M;
    std::vector<std::vector<int> > c;
};

// 数保持 c 的 (σ,τ) 对数；>1 即返回（只需知道是否恰好 1）
static int countPreserve(const std::vector<std::vector<int> > &c, int m, int M) {
    int cnt = 0;
    std::vector<int> p(m), q(M);
    for (int i = 0; i < m; ++i) p[i] = i;
    do {
        for (int j = 0; j < M; ++j) q[j] = j;
        do {
            bool ok = true;
            for (int i = 0; i < m && ok; ++i)
                for (int j = 0; j < M; ++j)
                    if (c[p[i]][q[j]] != c[i][j]) { ok = false; break; }
            if (ok && ++cnt > 1) return cnt;
        } while (std::next_permutation(q.begin(), q.end()));
    } while (std::next_permutation(p.begin(), p.end()));
    return cnt;
}

static bool tinyDfs(std::vector<std::vector<int> > &c, int m, int M, int idx,
                    int need, long long &budget) {
    if (need == 0) {
        for (int i = 0; i < m; ++i) {
            bool any = false;
            for (int j = 0; j < M; ++j) if (c[i][j]) { any = true; break; }
            if (!any) return false;
        }
        for (int j = 0; j < M; ++j) {
            bool any = false;
            for (int i = 0; i < m; ++i) if (c[i][j]) { any = true; break; }
            if (!any) return false;
        }
        return countPreserve(c, m, M) == 1;
    }
    if (idx >= m * M) return false;
    if (m * M - idx < need) return false;
    if (--budget < 0) return false;
    int i = idx / M, j = idx % M;
    c[i][j] = 1;
    if (tinyDfs(c, m, M, idx + 1, need - 1, budget)) return true;
    c[i][j] = 0;
    return tinyDfs(c, m, M, idx + 1, need, budget);
}

static bool tinySearch(int n, TinyDesign &out) {
    for (int m = 1; m <= 4 && m <= n; ++m)
        for (int M = 1; M <= 4 && M <= n; ++M) {
            if (m * M < n || m * M > 16) continue;
            std::vector<std::vector<int> > c(m, std::vector<int>(M, 0));
            long long budget = 400000;
            if (tinyDfs(c, m, M, 0, n, budget)) {
                out.m = m; out.M = M; out.c = c;
                return true;
            }
        }
    return false;
}

static int solveTiny(int n, int ans[]) {
    TinyDesign D;
    if (!tinySearch(n, D)) return 0;      // 只有 n=2 会走到这里
    const int m = D.m, M = D.M;
    std::vector<std::vector<int> > pos(m, std::vector<int>(M, 0));
    std::vector<std::vector<int> > rowPos(m), colPos(M);
    int cnt = 0;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < M; ++j)
            if (D.c[i][j]) {
                pos[i][j] = ++cnt;
                rowPos[i].push_back(cnt);
                colPos[j].push_back(cnt);
            }
    if (cnt != n) return 0;

    gQuery = gAddedge = 0;

    new_round();
    for (int i = 0; i < m; ++i)
        for (size_t t = 1; t < rowPos[i].size(); ++t)
            myAddedge(rowPos[i][t - 1], rowPos[i][t]);
    next_step();

    std::vector<int> rowCls(n + 1, -1), repR;
    for (int v = 1; v <= n; ++v) {
        int hit = -1;
        for (size_t t = 0; t < repR.size(); ++t)
            if (myQuery(v, repR[t])) { hit = (int)t; break; }
        if (hit < 0) { repR.push_back(v); hit = (int)repR.size() - 1; }
        rowCls[v] = hit;
    }

    new_round();
    for (int j = 0; j < M; ++j)
        for (size_t t = 1; t < colPos[j].size(); ++t)
            myAddedge(colPos[j][t - 1], colPos[j][t]);
    next_step();

    std::vector<int> colCls(n + 1, -1), repC;
    for (int v = 1; v <= n; ++v) {
        int hit = -1;
        for (size_t t = 0; t < repC.size(); ++t)
            if (myQuery(v, repC[t])) { hit = (int)t; break; }
        if (hit < 0) { repC.push_back(v); hit = (int)repC.size() - 1; }
        colCls[v] = hit;
    }

    if ((int)repR.size() != m || (int)repC.size() != M) return 0;
    std::vector<std::vector<int> > obs(m, std::vector<int>(M, 0));
    std::vector<std::vector<int> > bad(m, std::vector<int>(M, 0));
    for (int v = 1; v <= n; ++v) {
        int a = rowCls[v], b = colCls[v];
        if (obs[a][b]) bad[a][b] = 1; else obs[a][b] = v;
    }

    int sol = 0;
    std::vector<int> bp(m), bq(M), p(m), q(M);
    for (int i = 0; i < m; ++i) p[i] = i;
    do {
        for (int j = 0; j < M; ++j) q[j] = j;
        do {
            bool ok = true;
            for (int i = 0; i < m && ok; ++i)
                for (int j = 0; j < M; ++j) {
                    bool got = obs[p[i]][q[j]] != 0 && !bad[p[i]][q[j]];
                    if (got != (D.c[i][j] != 0)) { ok = false; break; }
                }
            if (ok) { ++sol; bp = p; bq = q; if (sol > 1) return 0; }
        } while (std::next_permutation(q.begin(), q.end()));
    } while (std::next_permutation(p.begin(), p.end()));
    if (sol != 1) return 0;

    std::vector<int> res(n + 1, 0), seen(n + 1, 0);
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < M; ++j) {
            if (!D.c[i][j]) continue;
            int v = obs[bp[i]][bq[j]], p2 = pos[i][j];
            if (v < 1 || v > n || p2 < 1 || p2 > n || res[p2]) return 0;
            res[p2] = v;
        }
    for (int p2 = 1; p2 <= n; ++p2) {
        if (res[p2] < 1 || res[p2] > n || seen[res[p2]]) return 0;
        seen[res[p2]] = 1;
    }
    for (int p2 = 1; p2 <= n; ++p2) ans[p2] = res[p2];
    return 1;
}

// ---------- 主过程 ----------
int solve(int n, int ans[]) {
    if (n == 1) {
        ans[1] = 1;
        return 1;
    }
    Design D;
    if (!buildDesign(n, D)) return 0;      // 无合法设计 ⇒ 无法唯一确定

    const int m = D.m, M = D.M;
    // --- 位置分配：cell[i][j] = 落在 G_i ∩ H_j 的那个位置 ---
    std::vector<std::vector<int> > cell(m, std::vector<int>(M, 0));
    std::vector<std::vector<int> > rowCols(m);   // 第 i 行有 1 的列（升序）
    for (int j = 0; j < M; ++j)
        for (size_t t = 0; t < D.colRows[j].size(); ++t)
            rowCols[D.colRows[j][t]].push_back(j);
    int pos = 0;
    for (int i = 0; i < m; ++i) {
        if ((int)rowCols[i].size() != D.sz[i]) return 0;   // 自检
        for (size_t t = 0; t < rowCols[i].size(); ++t)
            cell[i][rowCols[i][t]] = ++pos;
    }
    if (pos != n) return 0;

    gQuery = gAddedge = 0;

    // ================= 第一轮：G 划分 =================
    new_round();
    for (int i = 0; i < m; ++i) {
        int prev = 0;
        for (size_t t = 0; t < rowCols[i].size(); ++t) {
            int p = cell[i][rowCols[i][t]];
            if (prev) myAddedge(prev, p);
            prev = p;
        }
    }
    next_step();

    // 按互不相同的大小把值划分与 G 块配对
    std::vector<int> sizeToRow(n + 2, -1);
    for (int i = 0; i < m; ++i) {
        if (sizeToRow[D.sz[i]] != -1) return 0;
        sizeToRow[D.sz[i]] = i;
    }
    std::vector<int> rep, cnt, clsOf(n + 1, -1), order;
    std::vector<int> blockOf(n + 1, -1);          // 值 -> 行
    for (int v = 1; v <= n; ++v) {
        int hit = -1;
        for (size_t t = 0; t < order.size(); ++t) {
            int c = order[t];
            if (myQuery(v, rep[c])) { hit = c; break; }
        }
        if (hit < 0) {
            rep.push_back(v);
            cnt.push_back(1);
            order.push_back((int)rep.size() - 1);
            clsOf[v] = (int)rep.size() - 1;
        } else {
            clsOf[v] = hit;
            ++cnt[hit];
            // 把该 class 往前挪，让大块先被探测（省 query）
            for (size_t t = 0; t < order.size(); ++t)
                if (order[t] == hit) {
                    while (t > 0 && cnt[order[t - 1]] < cnt[order[t]]) {
                        std::swap(order[t - 1], order[t]);
                        --t;
                    }
                    break;
                }
        }
    }
    if ((int)rep.size() != m) return 0;
    for (int c = 0; c < m; ++c) {
        if (cnt[c] < 1 || cnt[c] > n) return 0;
        int row = (cnt[c] <= n) ? sizeToRow[cnt[c]] : -1;
        if (row < 0 || row >= m) return 0;
        for (int v = 1; v <= n; ++v)
            if (clsOf[v] == c) blockOf[v] = row;
    }
    for (int v = 1; v <= n; ++v)
        if (blockOf[v] < 0) return 0;

    // ================= 第二轮：H 划分 =================
    new_round();
    for (int j = 0; j < M; ++j) {
        int prev = 0;
        for (size_t t = 0; t < D.colRows[j].size(); ++t) {
            int p = cell[D.colRows[j][t]][j];
            if (prev) myAddedge(prev, p);
            prev = p;
        }
    }
    next_step();

    // 每列含哪些行 -> 位掩码（行位，WR 字）；行 -> 含它的列（列位，WC 字）
    const int WR = (m + 63) / 64;
    const int WC = (M + 63) / 64;
    std::vector<std::vector<u64> > colMask(M, std::vector<u64>(WR, 0));
    std::vector<std::vector<u64> > contain(m, std::vector<u64>(WC, 0));
    std::vector<int> colPop(M, 0);
    for (int j = 0; j < M; ++j) {
        colPop[j] = (int)D.colRows[j].size();
        for (size_t t = 0; t < D.colRows[j].size(); ++t) {
            int i = D.colRows[j][t];
            colMask[j][i >> 6] |= 1ULL << (i & 63);
            contain[i][j >> 6] |= 1ULL << (j & 63);
        }
    }
    // 按 popcount 递增的列集合，便于“这一列还能不能再塞人”的剪枝
    std::vector<std::vector<u64> > popGe;
    int maxPop = 0;
    for (int j = 0; j < M; ++j) maxPop = std::max(maxPop, colPop[j]);
    popGe.assign(maxPop + 2, std::vector<u64>(WC, 0));
    for (int k = 0; k <= maxPop + 1; ++k)
        for (int j = 0; j < M; ++j)
            if (colPop[j] >= k) popGe[k][j >> 6] |= 1ULL << (j & 63);

    // class：rep/cnt/mask/possible(位图，按列)
    std::vector<int> rep2, cnt2, membersFlatStart;
    std::vector<std::vector<u64> > mask2, poss;   // mask2: 行位(WR)；poss: 列位(WC)
    std::vector<std::vector<int> > members;   // 每 class 的值列表
    std::vector<int> order2;
    std::vector<int> clsOf2(n + 1, -1);

    for (int i = 0; i < m; ++i) {
        // 该行的所有位置对应的值（= B_i 里的值）一次性取出
        std::vector<int> vals;
        for (int v = 1; v <= n; ++v)
            if (blockOf[v] == i) vals.push_back(v);
        for (size_t t = 0; t < vals.size(); ++t) {
            int v = vals[t];
            int hit = -1;
            for (size_t q = 0; q < order2.size(); ++q) {
                int c = order2[q];
                if (mask2[c][i >> 6] >> (i & 63) & 1ULL) continue;  // 每列每行至多一个
                if (cnt2[c] >= maxPop) continue;
                // 该 class 还有希望成为“含 i 且 popcount >= cnt+1”的列
                bool ok = false;
                for (int w = 0; w < WC; ++w)
                    if (poss[c][w] & contain[i][w]) { ok = true; break; }
                if (!ok) continue;
                if (myQuery(v, rep2[c])) { hit = c; break; }
            }
            if (hit < 0) {
                hit = (int)rep2.size();
                rep2.push_back(v);
                cnt2.push_back(1);
                mask2.push_back(std::vector<u64>(WR, 0));
                mask2[hit][i >> 6] |= 1ULL << (i & 63);
                std::vector<u64> p(contain[i]);
                for (int w = 0; w < WC; ++w) p[w] &= popGe[1][w];
                poss.push_back(p);
                members.push_back(std::vector<int>(1, v));
                order2.push_back(hit);
            } else {
                ++cnt2[hit];
                mask2[hit][i >> 6] |= 1ULL << (i & 63);
                for (int w = 0; w < WC; ++w) poss[hit][w] &= contain[i][w];
                if (cnt2[hit] <= maxPop)
                    for (int w = 0; w < WC; ++w) poss[hit][w] &= popGe[cnt2[hit]][w];
                else
                    for (int w = 0; w < WC; ++w) poss[hit][w] = 0;
                members[hit].push_back(v);
                for (size_t q = 0; q < order2.size(); ++q)
                    if (order2[q] == hit) {
                        while (q > 0 && cnt2[order2[q - 1]] < cnt2[order2[q]]) {
                            std::swap(order2[q - 1], order2[q]);
                            --q;
                        }
                        break;
                    }
            }
            clsOf2[v] = hit;
        }
    }

    // class 的 mask 必须与某个列模式完全相同，且 cnt = popcount
    if ((int)rep2.size() != M) return 0;
    std::vector<int> clsToCol(rep2.size(), -1);
    std::vector<int> usedCol(M, 0);
    for (size_t c = 0; c < rep2.size(); ++c) {
        for (int j = 0; j < M; ++j) {
            if (usedCol[j]) continue;
            if (colPop[j] != cnt2[c]) continue;
            if (colMask[j] == mask2[c]) { clsToCol[c] = j; usedCol[j] = 1; break; }
        }
        if (clsToCol[c] < 0) return 0;
    }

    // A(p) = B_i ∩ C_j 的唯一元素
    std::vector<int> res(n + 1, 0);
    for (size_t c = 0; c < rep2.size(); ++c) {
        int j = clsToCol[c];
        for (size_t t = 0; t < members[c].size(); ++t) {
            int v = members[c][t];
            int i = blockOf[v];
            int p = cell[i][j];
            if (p <= 0 || p > n || res[p] != 0) return 0;
            res[p] = v;
        }
    }
    std::vector<int> seen(n + 1, 0);
    for (int p = 1; p <= n; ++p) {
        if (res[p] < 1 || res[p] > n || seen[res[p]]) return 0;
        seen[res[p]] = 1;
    }
    for (int p = 1; p <= n; ++p) ans[p] = res[p];
    return 1;
}

}  // namespace

int query_permutation(int n, int ans[]) {
    // n=1 平凡；n<=8 走“格矩阵自同构”穷举（覆盖 4/5/7/8 这些“块认不出但仍可判定”的 n，
    // n=2 无解 ⇒ 返回 0，与样例一第二组一致）；n>=9 走已验证的构造 + 相互配对路径。
    if (n == 1) { ans[1] = 1; return 1; }
    if (n <= 8) return solveTiny(n, ans);
    return solve(n, ans);
}
