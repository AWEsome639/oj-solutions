// LibreOJ #2151  "SCOI2005"  Qi Shi Jing Shen  (Knight Spirit)
// displayId 2151, API id 2151.
//
// Problem: 5x5 board, 12 black (1) and 12 white (0) knights plus one empty
// cell (*).  A move takes a knight that attacks the empty cell (knight jump:
// +-(1,2) or +-(2,1)) and moves it onto the empty cell.  For each of T<=10
// boards, print the minimum number of moves to reach the fixed goal board
// (all 1s in the top-right triangle, all 0s in the bottom-left triangle,
// '*' at the centre), or -1 if more than 15 moves are needed.
//
// Goal board:
//   11111
//   01111
//   00*11
//   00001
//   00000
//
// Algorithm: IDA* (iterative deepening A*) with an admissible heuristic.
//   h = number of cells that contain a knight whose colour differs from the
//       goal colour of that cell (cells holding the empty cell are not
//       counted).
//
// Admissibility proof: one move takes one knight from cell q to the empty
// cell p.  h can change only at p and q:
//   - at q the knight disappears, so h loses at most 1 (0 or 1);
//   - at p a knight appears, so h gains at most 1 (0 or 1).
//   Hence h decreases by at most 1 per move: h <= (#moves still needed), so
//   pruning g + h > limit never discards a solution of length <= limit.
//   h == 0 forces every knight to be in its goal cell; the remaining cell is
//   then the goal empty cell, i.e. the board equals the goal.
//
// IDA* tries limits 0,1,...,15 in order.  The first limit for which the DFS
// finds the goal is the minimum number of moves (standard iterative
// deepening: all shorter limits were exhausted), and if none up to 15 the
// answer is -1.
//
// Extra pruning: the empty cell never moves back to the cell it just left
// (such a move immediately undoes the previous one and cannot be part of a
// shortest path).  Moves whose h-delta is -1 (they put a knight into its goal
// cell) are tried first.
//
// Complexity: IDA* explores O(b^15) nodes in the worst case with branching
// b <= 8, but the h-pruning keeps the searched tree small; the state space
// (25!/(12!12!1!)) is finite and 15 is the fixed bound.
//
// Memory: O(25) board + neighbour table.
//
// Overflow: none, all counters are small ints.  Pure standard IO, no fileIo.

#include <cstdio>

static const int SZ = 25;
static const int GOAL[SZ] = {
    1, 1, 1, 1, 1,
    0, 1, 1, 1, 1,
    0, 0, 2, 1, 1,
    0, 0, 0, 0, 1,
    0, 0, 0, 0, 0
};

static const int DX[8] = {1, 1, 2, 2, -1, -1, -2, -2};
static const int DY[8] = {2, -2, 1, -1, 2, -2, 1, -1};

int nb[SZ][8];     // knight-move neighbours of each cell
int nbCnt[SZ];

int board[SZ];     // 0 = white knight, 1 = black knight, 2 = empty
int emptyPos;
int depthLim;

// number of knights standing on a cell that is not their goal cell
int misplaced() {
    int c = 0;
    for (int i = 0; i < SZ; ++i)
        if (board[i] != 2 && board[i] != GOAL[i]) ++c;
    return c;
}

// depth-first search with bound g + h <= depthLim
// g = moves done, e = current empty cell, hh = current h, prev = cell the
// empty cell came from (do not move back into it)
bool dfs(int g, int e, int hh, int prev) {
    if (hh == 0) return true;               // every knight is home
    if (g + hh > depthLim) return false;    // admissible pruning
    for (int pass = 0; pass < 2; ++pass) {
        for (int t = 0; t < nbCnt[e]; ++t) {
            int q = nb[e][t];
            if (q == prev) continue;
            int x = board[q];
            int delta = (x != GOAL[e]) - (x != GOAL[q]);
            if (pass == 0) {
                if (delta != -1) continue;  // first try h-improving moves
            } else {
                if (delta == -1) continue;
            }
            board[e] = x;
            board[q] = 2;
            if (dfs(g + 1, q, hh + delta, e)) {
                board[e] = 2;               // restore (kept consistent even
                board[q] = x;               // though the answer is returned)
                return true;
            }
            board[e] = 2;
            board[q] = x;
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            int idx = i * 5 + j;
            nbCnt[idx] = 0;
            for (int d = 0; d < 8; ++d) {
                int ni = i + DX[d];
                int nj = j + DY[d];
                if (ni >= 0 && ni < 5 && nj >= 0 && nj < 5)
                    nb[idx][nbCnt[idx]++] = ni * 5 + nj;
            }
        }
    }

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        char line[8];
        for (int i = 0; i < 5; ++i) {
            if (scanf("%s", line) != 1) return 0;
            for (int j = 0; j < 5; ++j) {
                char ch = line[j];
                int idx = i * 5 + j;
                if (ch == '*') {
                    board[idx] = 2;
                    emptyPos = idx;
                } else {
                    board[idx] = ch - '0';
                }
            }
        }
        int ans = -1;
        int h0 = misplaced();
        for (int lim = 0; lim <= 15; ++lim) {
            depthLim = lim;
            if (dfs(0, emptyPos, h0, -1)) {
                ans = lim;
                break;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
