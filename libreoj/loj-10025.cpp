// LOJ #10025 是占位页（submittable=false），正文指向 LOJ #2591「NOIP2009」靶形数独。
// 本文件按 #2591 的题面实现：9x9 数独，每格分值 = 10 - max(|r-4|,|c-4|)，
// 求所有合法填法中 sum(分值 * 填入数字) 的最大值；无解输出 -1。
// 限制（#2591）：2000 ms / 128 MiB。
//
// 算法：位掩码维护行/列/宫已用数字（bit 1..9），
//       DFS 每次选「候选数最少」的空格（MRV）分支；
//       用「每格取候选集中最大数字」得到的上界做分支限界（只用于剪枝，不影响正确性）。
//       搜索覆盖全部合法填法，因此答案是精确最大值。

#include <cstdio>
#include <cstring>

namespace {

const int FULL = 0x3FE;  // 数字 1..9 对应 bit 1..9

int board[9][9];
int cellScore[9][9];
int boxOf[9][9];
int rowMask[9], colMask[9], boxMask[9];
int emptyR[81], emptyC[81];
int best;

void initTables() {
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int dr = (r > 4 ? r - 4 : 4 - r);
            int dc = (c > 4 ? c - 4 : 4 - c);
            int d = (dr > dc ? dr : dc);  // 到中心的切比雪夫距离
            cellScore[r][c] = 10 - d;     // 0->10, 1->9, 2->8, 3->7, 4->6
            boxOf[r][c] = (r / 3) * 3 + (c / 3);
        }
    }
}

// 返回：是否在 givens 里已经出现冲突
bool loadBoard() {
    bool bad = false;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int v = 0;
            if (std::scanf("%d", &v) != 1) v = 0;
            if (v < 0 || v > 9) { bad = true; v = 0; }
            board[r][c] = v;
            if (v == 0) continue;
            int bit = 1 << v;
            int b = boxOf[r][c];
            if ((rowMask[r] & bit) || (colMask[c] & bit) || (boxMask[b] & bit)) bad = true;
            rowMask[r] |= bit;
            colMask[c] |= bit;
            boxMask[b] |= bit;
        }
    }
    return !bad;
}

void dfs(int sum, int n) {
    if (n == 0) {
        if (sum > best) best = sum;
        return;
    }

    // 一趟扫描同时：算上界、判死路、选 MRV 格子
    int ub = sum;
    int pick = -1, pickCnt = 10, pickMask = 0;
    for (int i = 0; i < n; ++i) {
        const int r = emptyR[i], c = emptyC[i];
        int used = rowMask[r] | colMask[c] | boxMask[boxOf[r][c]];
        int cand = FULL & ~used;
        if (cand == 0) return;  // 该格无数可填，死路
        int cnt = __builtin_popcount((unsigned)cand);
        // cand 只含 bit 1..9，clz 得到最高位即该格能取的最大数字
        int maxDigit = 31 - __builtin_clz((unsigned)cand);
        ub += maxDigit * cellScore[r][c];
        if (cnt < pickCnt) {
            pickCnt = cnt;
            pick = i;
            pickMask = cand;
        }
    }
    if (ub <= best) return;  // 上界不超过当前最优，剪掉

    const int r = emptyR[pick], c = emptyC[pick];
    const int b = boxOf[r][c];
    const int sc = cellScore[r][c];

    // 把选中的格子换到末尾（顺序无关），递归时只看前 n-1 个
    emptyR[pick] = emptyR[n - 1];
    emptyC[pick] = emptyC[n - 1];

    int cand = pickMask;
    while (cand) {
        int bit = cand & (-cand);
        cand ^= bit;
        int d = __builtin_ctz((unsigned)bit);

        board[r][c] = d;
        rowMask[r] |= bit;
        colMask[c] |= bit;
        boxMask[b] |= bit;
        dfs(sum + d * sc, n - 1);
        rowMask[r] &= ~bit;
        colMask[c] &= ~bit;
        boxMask[b] &= ~bit;
        board[r][c] = 0;
    }

    emptyR[pick] = r;
    emptyC[pick] = c;
}

}  // namespace

int main() {
    initTables();
    std::memset(rowMask, 0, sizeof(rowMask));
    std::memset(colMask, 0, sizeof(colMask));
    std::memset(boxMask, 0, sizeof(boxMask));

    if (!loadBoard()) {
        std::printf("-1\n");
        return 0;
    }

    int n = 0, sum = 0;
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            if (board[r][c] == 0) {
                emptyR[n] = r;
                emptyC[n] = c;
                ++n;
            } else {
                sum += board[r][c] * cellScore[r][c];
            }
        }
    }

    best = -1;
    dfs(sum, n);
    std::printf("%d\n", best);
    return 0;
}
