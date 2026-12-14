#include <bits/stdc++.h>
using namespace std;

/* Target sudoku: DFS with bitmask candidates and "minimum remaining values"
   cell selection, plus an optimistic bound for pruning. */

int g[9][9];
int rowMask[9], colMask[9], boxMask[9];
int weight[9][9];
int bestScore = -1;

static inline int boxOf(int r, int c) { return (r / 3) * 3 + c / 3; }

struct Cell { int r, c; };
vector<Cell> empties;

void dfs(int idx, int score, int remainMax) {
    if (idx == (int)empties.size()) {
        if (score > bestScore) bestScore = score;
        return;
    }
    if (score + remainMax <= bestScore) return;
    /* choose the empty cell with the fewest candidates */
    int pick = -1, bestCnt = 10, bestMask = 0;
    for (int i = idx; i < (int)empties.size(); ++i) {
        int r = empties[i].r, c = empties[i].c;
        int used = rowMask[r] | colMask[c] | boxMask[boxOf(r, c)];
        int avail = (~used) & 0x1FF;
        int cnt = __builtin_popcount((unsigned)avail);
        if (cnt < bestCnt) {
            bestCnt = cnt; pick = i; bestMask = avail;
            if (cnt <= 1) break;
        }
    }
    if (pick == -1) return;
    if (bestCnt == 0) return;
    swap(empties[idx], empties[pick]);
    int r = empties[idx].r, c = empties[idx].c, w = weight[r][c];
    int b = boxOf(r, c);
    /* try the most profitable digits first */
    int order[9], on = 0;
    for (int d = 9; d >= 1; --d) if (bestMask >> (d - 1) & 1) order[on++] = d;
    for (int t = 0; t < on; ++t) {
        int d = order[t];
        rowMask[r] |= 1 << (d - 1);
        colMask[c] |= 1 << (d - 1);
        boxMask[b] |= 1 << (d - 1);
        dfs(idx + 1, score + d * w, remainMax - (9 - d) * w);
        rowMask[r] &= ~(1 << (d - 1));
        colMask[c] &= ~(1 << (d - 1));
        boxMask[b] &= ~(1 << (d - 1));
    }
    swap(empties[idx], empties[pick]);
}

int main() {
    int base = 0;
    memset(rowMask, 0, sizeof(rowMask));
    memset(colMask, 0, sizeof(colMask));
    memset(boxMask, 0, sizeof(boxMask));
    bool bad = false;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            scanf("%d", &g[r][c]);
            int d1 = min(r, 8 - r), d2 = min(c, 8 - c);
            weight[r][c] = 6 + min(d1, d2);
            if (g[r][c]) {
                int d = g[r][c], b = boxOf(r, c);
                int bit = 1 << (d - 1);
                if ((rowMask[r] | colMask[c] | boxMask[b]) & bit) bad = true;
                rowMask[r] |= bit; colMask[c] |= bit; boxMask[b] |= bit;
                base += d * weight[r][c];
            } else {
                empties.push_back((Cell){r, c});
            }
        }
    if (bad) { printf("-1\n"); return 0; }
    int remainMax = 0;
    for (size_t i = 0; i < empties.size(); ++i)
        remainMax += 9 * weight[empties[i].r][empties[i].c];
    dfs(0, base, remainMax);
    printf("%d\n", bestScore);
    return 0;
}
