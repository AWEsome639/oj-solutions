// UOJ #532 【美团杯2020】热身题  —— output-only: 提交 warmup1.out
//
// 题意：一个 9x9 数独，外加若干条“温度计”曲线。
//   1) 数字 1-9 在每行/每列/每宫各出现恰好一次；
//   2) 对每条曲线，从带圆球(bulb)的一端开始，曲线经过的格子上的数字严格递增。
//   曲线经过哪些格子，全部画在题面图片 shudu.png 里（warmup1.in 是空文件）。
//
// 本程序把从图片里逐像素读出的 8 条曲线 + 6 个已知数编码进约束，用 DFS 求解，
// 输出 9 行答案（与 warmup1.out 的内容一致）。
//
// 编译：g++ -O2 -std=c++14 -Wall -Wextra -o uoj-532 uoj-532.cpp
// 运行：./uoj-532            # 打印答案
//       ./uoj-532 > warmup1.out
#include <cstdio>

static const int N = 9;
static const int CELLS = N * N;

// ---- 已知数（行,列 从 0 开始） ----
struct Given { int r, c, v; };
static const Given GIVENS[] = {
    {2, 4, 1}, {3, 5, 8}, {4, 6, 9}, {5, 7, 8}, {8, 0, 5}, {8, 2, 4}
};
static const int NGIVENS = 6;

// ---- 温度计：每条形如 {行,列} 序列，第一个格子是带圆球的一端；沿序列严格递增 ----
// 读法（图片坐标，格子边长 74/3 px）：曲线沿格子中心走，只擦到角的格子不算。
static const int NT = 8;
static const int TL[NT][8][2] = {
    // A: 上方中间，灯泡在中列第 3 行的 "M" 形（V 形凹口落在 (1,4) 格心）
    {{2,3},{1,3},{0,3},{1,4},{0,5},{1,5},{2,5}},
    // B: 右上横线，灯泡在最右
    {{1,8},{1,7},{1,6}},
    // C: 右上短竖线，灯泡在下
    {{3,7},{2,7}},
    // D: 中间偏左长竖线，灯泡在下
    {{7,3},{6,3},{5,3},{4,3}},
    // E: 右下折线，灯泡在右
    {{8,7},{8,6},{7,6},{6,6},{5,6}},
    // F: 最右长竖线，灯泡在上
    {{5,8},{6,8},{7,8},{8,8}},
    // L: 左侧 "D" 形回钩，灯泡在左下
    {{6,0},{5,0},{4,0},{3,0},{3,1},{4,2},{5,1}},
    // M: 中间小回钩，灯泡在上
    {{4,5},{5,4},{6,5},{7,5}}
};
static const int TLEN[NT] = {7, 3, 2, 4, 5, 4, 7, 4};

static int grid[CELLS];
static unsigned rowMask[N], colMask[N], boxMask[N];
static int chainId[CELLS];   // 该格属于哪条曲线，-1 表示不属于
static int chainPos[CELLS];  // 在该曲线里的下标

static bool put(int r, int c, int v) {
    int i = r * N + c, b = (r / 3) * 3 + c / 3;
    if (grid[i] != 0) return grid[i] == v;
    unsigned bit = 1u << v;
    if ((rowMask[r] & bit) || (colMask[c] & bit) || (boxMask[b] & bit)) return false;
    grid[i] = v;
    rowMask[r] |= bit; colMask[c] |= bit; boxMask[b] |= bit;
    return true;
}

static void undo(int r, int c, int v) {
    int i = r * N + c, b = (r / 3) * 3 + c / 3;
    unsigned bit = 1u << v;
    grid[i] = 0;
    rowMask[r] &= ~bit; colMask[c] &= ~bit; boxMask[b] &= ~bit;
}

// 该格放 v 是否与曲线约束相容（只看已填的相邻格 + 递增的下标区间）
static bool chainOk(int r, int c, int v) {
    int id = chainId[r * N + c];
    if (id < 0) return true;
    int k = TLEN[id], i = chainPos[r * N + c];
    if (v < i + 1 || v > N - (k - 1 - i)) return false;
    if (i > 0) {
        int vp = grid[TL[id][i - 1][0] * N + TL[id][i - 1][1]];
        if (vp != 0 && vp >= v) return false;
    }
    if (i + 1 < k) {
        int vn = grid[TL[id][i + 1][0] * N + TL[id][i + 1][1]];
        if (vn != 0 && vn <= v) return false;
    }
    return true;
}

static long long nodes = 0;
static int solutions = 0;

static void dfs() {
    ++nodes;
    if (solutions > 0) return;              // 只要第一个解
    int best = -1, bestCnt = 10;
    unsigned bestMask = 0;
    for (int i = 0; i < CELLS; ++i) {
        if (grid[i] != 0) continue;
        int r = i / N, c = i % N, b = (r / 3) * 3 + c / 3;
        unsigned m = rowMask[r] | colMask[c] | boxMask[b];
        // 真实候选数：既要避开行/列/宫已用的值，又要落在曲线给该格留的取值区间内
        int lo = 1, hi = N;
        int id = chainId[i];
        if (id >= 0) {
            int k = TLEN[id], pos = chainPos[i];
            lo = pos + 1;
            hi = N - (k - 1 - pos);
        }
        int cnt = 0;
        for (int v = lo; v <= hi; ++v) if (!((m >> v) & 1u)) ++cnt;
        if (cnt == 0) return;   // 该格已无值可填 -> 回溯
        if (cnt < bestCnt) { bestCnt = cnt; best = i; bestMask = m; }
    }
    if (best < 0) { ++solutions; return; }
    int r = best / N, c = best % N;
    for (int v = 1; v <= N; ++v) {
        if ((bestMask >> v) & 1u) continue;
        if (!chainOk(r, c, v)) continue;
        put(r, c, v);
        dfs();
        if (solutions > 0) return;   // 找到解：保留棋盘，逐层退出
        undo(r, c, v);
    }
}

int main() {
    for (int i = 0; i < CELLS; ++i) { chainId[i] = -1; chainPos[i] = -1; }
    for (int t = 0; t < NT; ++t)
        for (int i = 0; i < TLEN[t]; ++i) {
            int r = TL[t][i][0], c = TL[t][i][1];
            chainId[r * N + c] = t;
            chainPos[r * N + c] = i;
        }

    for (int i = 0; i < NGIVENS; ++i)
        if (!put(GIVENS[i].r, GIVENS[i].c, GIVENS[i].v)) { std::printf("bad givens\n"); return 1; }

    dfs();

    if (solutions == 0) { std::printf("no solution\n"); return 1; }
    std::fprintf(stderr, "nodes=%lld\n", nodes);
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (c) std::printf(" ");
            std::printf("%d", grid[r * N + c]);
        }
        std::printf("\n");
    }
    return 0;
}
