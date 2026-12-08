// UOJ #650 【美团杯2021】N. 热身题
// 提交形态：附件只含 warmup1.in（内容为单个换行），无 *.h / grader.cpp
//        => 标准 IO 的输出型（output-only）题，必须自带 main，程序自行打印答案。
// 模型：13x12 个横向格线 + 12x13 个纵向格线，要求全部画出的线恰好构成一个
//       不分叉、不间断的回路；带数字的格子四周画线数 = 该数字。
// 求解：数回（Slitherlink）。格点度数只能是 0 或 2；按“格子四周和”“格点度数”
//       两条约束做传播，再对未定边 DFS + 回溯。
// 复杂度：DFS 最坏 O(2^312)，本题实测（含传播）展开结点数 1，秒级出解。

#include <cstdio>
#include <cstring>
#include <vector>

static const int N = 12;   // 12 x 12 个格子
// 题面图片里的数字：-1 表示该格没有数字
static const int clue[N][N] = {
    { 2,-1,-1,-1, 2,-1,-1, 1, 2, 3, 2,-1},
    { 2, 2, 2, 2, 2,-1, 1,-1,-1,-1,-1, 3},
    { 1,-1, 1,-1, 3,-1, 2,-1,-1,-1,-1, 3},
    { 1,-1, 2,-1, 3,-1, 3, 1, 2, 3, 2,-1},
    { 1,-1, 3,-1, 3,-1, 2,-1,-1,-1,-1,-1},
    { 1,-1,-1,-1, 3,-1, 1,-1,-1, 1,-1, 0},
    {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1},
    { 2,-1, 2, 2,-1, 3,-1, 3, 2, 1, 2, 3},
    { 1,-1, 1,-1,-1,-1,-1,-1,-1, 2,-1,-1},
    { 2, 3, 2,-1,-1, 3,-1, 3,-1, 3,-1, 2},
    { 1,-1, 1,-1,-1, 2,-1, 2,-1, 2,-1,-1},
    { 2,-1, 2, 2,-1, 3, 2, 3,-1, 3,-1, 1}
};

// H[r][c] : 格点行 r (0..12) 上，第 c 段横线 (c = 0..11)
// V[r][c] : 第 r 行格子 (0..11) 与下一行之间的竖线，位于格点列 c (0..12)
// 取值 -1 未定 / 0 未连 / 1 已连
static int H[13][12];
static int V[12][13];

static inline int getH(int r, int c) { return H[r][c]; }
static inline int getV(int r, int c) { return V[r][c]; }

static bool propagate()
{
    bool changed = true;
    while (changed) {
        changed = false;
        // 格点：度数必须为 0 或 2
        for (int r = 0; r <= N; ++r) {
            for (int c = 0; c <= N; ++c) {
                int one = 0, unk = 0;
                int er[4], ec[4], ek[4];
                for (int d = 0; d < 4; ++d) {
                    int kind;
                    int rr, cc;
                    if (d == 0)      { kind = 0; rr = r;     cc = c - 1; } // 左横线 H[r][c-1]
                    else if (d == 1) { kind = 0; rr = r;     cc = c;     } // 右横线 H[r][c]
                    else if (d == 2) { kind = 1; rr = r - 1; cc = c;     } // 上竖线 V[r-1][c]
                    else             { kind = 1; rr = r;     cc = c;     } // 下竖线 V[r][c]
                    bool ok;
                    if (kind == 0) ok = (rr >= 0 && rr <= N && cc >= 0 && cc < N);
                    else           ok = (rr >= 0 && rr < N && cc >= 0 && cc <= N);
                    if (!ok) continue;
                    int v = kind == 0 ? getH(rr, cc) : getV(rr, cc);
                    if (v == 1) ++one;
                    else if (v < 0) { er[unk] = rr; ec[unk] = cc; ek[unk] = kind; ++unk; }
                }
                if (one > 2) return false;
                if (one == 2) {
                    for (int i = 0; i < unk; ++i) {
                        if (ek[i] == 0) H[er[i]][ec[i]] = 0; else V[er[i]][ec[i]] = 0;
                        changed = true;
                    }
                } else if (one == 1) {
                    if (unk == 0) return false;
                    if (unk == 1) {
                        if (ek[0] == 0) H[er[0]][ec[0]] = 1; else V[er[0]][ec[0]] = 1;
                        changed = true;
                    }
                } else { // one == 0
                    if (unk == 1) {
                        if (ek[0] == 0) H[er[0]][ec[0]] = 0; else V[er[0]][ec[0]] = 0;
                        changed = true;
                    }
                }
            }
        }
        // 格子：四周画线数 = 数字
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                int t = clue[i][j];
                if (t < 0) continue;
                int one = 0, unk = 0;
                int er[4], ec[4], ek[4];
                int kinds[4] = {0, 0, 1, 1};
                int rs[4] = {i, i + 1, i, i};
                int cs[4] = {j, j, j, j + 1};
                for (int d = 0; d < 4; ++d) {
                    int v = kinds[d] == 0 ? getH(rs[d], cs[d]) : getV(rs[d], cs[d]);
                    if (v == 1) ++one;
                    else if (v < 0) { er[unk] = rs[d]; ec[unk] = cs[d]; ek[unk] = kinds[d]; ++unk; }
                }
                if (one > t || one + unk < t) return false;
                if (one == t && unk) {
                    for (int k = 0; k < unk; ++k) {
                        if (ek[k] == 0) H[er[k]][ec[k]] = 0; else V[er[k]][ec[k]] = 0;
                        changed = true;
                    }
                } else if (one + unk == t && unk) {
                    for (int k = 0; k < unk; ++k) {
                        if (ek[k] == 0) H[er[k]][ec[k]] = 1; else V[er[k]][ec[k]] = 1;
                        changed = true;
                    }
                }
            }
        }
    }
    return true;
}

static int par[13 * 13];
static int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
static void unite(int a, int b) { a = find(a); b = find(b); if (a != b) par[a] = b; }

// 全部边已定后做最终校验
static bool check_final()
{
    for (int r = 0; r <= N; ++r)
        for (int c = 0; c < N; ++c)
            if (H[r][c] < 0) return false;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c <= N; ++c)
            if (V[r][c] < 0) return false;
    for (int r = 0; r <= N; ++r) {
        for (int c = 0; c <= N; ++c) {
            int d = 0;
            if (c > 0)  d += H[r][c - 1];
            if (c < N)  d += H[r][c];
            if (r > 0)  d += V[r - 1][c];
            if (r < N)  d += V[r][c];
            if (d != 0 && d != 2) return false;
        }
    }
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (clue[i][j] >= 0 &&
                H[i][j] + H[i + 1][j] + V[i][j] + V[i][j + 1] != clue[i][j]) return false;
    // 单一连通分量（一个回路）
    for (int k = 0; k < 13 * 13; ++k) par[k] = k;
    int cnt = 0, first = -1;
    for (int r = 0; r <= N; ++r)
        for (int c = 0; c < N; ++c)
            if (H[r][c]) { ++cnt; if (first < 0) first = r * 13 + c; unite(r * 13 + c, r * 13 + c + 1); }
    for (int r = 0; r < N; ++r)
        for (int c = 0; c <= N; ++c)
            if (V[r][c]) { ++cnt; if (first < 0) first = r * 13 + c; unite(r * 13 + c, (r + 1) * 13 + c); }
    if (cnt == 0) return false;
    int rt = -1;
    for (int r = 0; r <= N; ++r)
        for (int c = 0; c < N; ++c)
            if (H[r][c]) {
                if (rt < 0) rt = find(r * 13 + c);
                else if (find(r * 13 + c) != rt) return false;
            }
    for (int r = 0; r < N; ++r)
        for (int c = 0; c <= N; ++c)
            if (V[r][c]) {
                if (rt < 0) rt = find(r * 13 + c);
                else if (find(r * 13 + c) != rt) return false;
            }
    return true;
}

static bool solved = false;

static void dfs()
{
    if (solved) return;
    int saveH[13][12], saveV[12][13];
    std::memcpy(saveH, H, sizeof(H));
    std::memcpy(saveV, V, sizeof(V));
    if (!propagate()) {
        std::memcpy(H, saveH, sizeof(H));
        std::memcpy(V, saveV, sizeof(V));
        return;
    }
    if (check_final()) { solved = true; return; }
    // 选一条最有希望的未定边（两端已知度数之和最大者）
    int br = -1, bc = -1, bk = -1, bestScore = -1;
    for (int r = 0; r <= N; ++r)
        for (int c = 0; c < N; ++c)
            if (H[r][c] < 0) {
                int s = 0;
                if (c > 0 && H[r][c - 1] == 1) ++s;
                if (c < N && H[r][c + 1] == 1) ++s;
                if (r > 0 && V[r - 1][c] == 1) ++s;
                if (r < N && V[r][c] == 1) ++s;
                if (s > bestScore) { bestScore = s; br = r; bc = c; bk = 0; }
            }
    for (int r = 0; r < N; ++r)
        for (int c = 0; c <= N; ++c)
            if (V[r][c] < 0) {
                int s = 0;
                if (r < N) { if (c > 0 && H[r][c - 1] == 1) ++s; if (c < N && H[r][c] == 1) ++s; }
                if (r + 1 <= N) { if (c > 0 && H[r + 1][c - 1] == 1) ++s; if (c < N && H[r + 1][c] == 1) ++s; }
                if (s > bestScore) { bestScore = s; br = r; bc = c; bk = 1; }
            }
    if (br < 0) { std::memcpy(H, saveH, sizeof(H)); std::memcpy(V, saveV, sizeof(V)); return; }
    for (int val = 1; val >= 0; --val) {
        std::memcpy(H, saveH, sizeof(H));
        std::memcpy(V, saveV, sizeof(V));
        propagate();                       // 回到本层传播后的状态
        if (bk == 0) H[br][bc] = val; else V[br][bc] = val;
        dfs();
        if (solved) return;
    }
    std::memcpy(H, saveH, sizeof(H));
    std::memcpy(V, saveV, sizeof(V));
}

int main()
{
    std::memset(H, -1, sizeof(H));
    std::memset(V, -1, sizeof(V));
    dfs();
    if (!solved) { std::printf("no solution\n"); return 1; }
    // 输出 25 行：前 13 行 x 12 列是横线，后 12 行 x 13 列是竖线
    char buf[16];
    for (int r = 0; r <= N; ++r) {
        for (int c = 0; c < N; ++c) buf[c] = char('0' + H[r][c]);
        buf[N] = '\0';
        std::printf("%s\n", buf);
    }
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c <= N; ++c) buf[c] = char('0' + V[r][c]);
        buf[N + 1] = '\0';
        std::printf("%s\n", buf);
    }
    return 0;
}
