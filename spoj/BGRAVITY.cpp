#include <bits/stdc++.h>
using namespace std;
static const int MAXC = 30;
int R, C, SZ;
vector<string> board;
vector<array<signed char, MAXC>> outCol;
vector<array<int, MAXC>> stopRow;

inline void buildLeaf(int row) {
    int v = SZ + row;
    for (int c = 0; c < C; ++c) {
        if (row >= R) { outCol[v][c] = (signed char)c; stopRow[v][c] = -1; continue; }
        if (board[row][c] != '.' || row == R - 1) {
            outCol[v][c] = (signed char)c; stopRow[v][c] = row; continue;
        }
        char below = board[row + 1][c];
        if (below == 'X') {
            outCol[v][c] = (signed char)c; stopRow[v][c] = row;
        } else if (below == '.') {
            outCol[v][c] = (signed char)c; stopRow[v][c] = -1;
        } else {
            if (c > 0 && board[row][c - 1] == '.' && board[row + 1][c - 1] == '.') {
                outCol[v][c] = (signed char)(c - 1); stopRow[v][c] = -1;
            } else if (c + 1 < C && board[row][c + 1] == '.' && board[row + 1][c + 1] == '.') {
                outCol[v][c] = (signed char)(c + 1); stopRow[v][c] = -1;
            } else {
                outCol[v][c] = (signed char)c; stopRow[v][c] = row;
            }
        }
    }
}
inline void pull(int v) {
    int L = v << 1, Rt = L | 1;
    for (int c = 0; c < C; ++c) {
        int col = outCol[L][c];
        int st = stopRow[L][c];
        if (st != -1) {
            outCol[v][c] = (signed char)col;
            stopRow[v][c] = st;
        } else {
            outCol[v][c] = outCol[Rt][col];
            stopRow[v][c] = stopRow[Rt][col];
        }
    }
}
inline void updateRow(int row) {
    if (row < 0 || row >= R) return;
    buildLeaf(row);
    for (int v = (SZ + row) >> 1; v >= 1; v >>= 1) pull(v);
}
int main() {
    if (scanf("%d %d", &R, &C) != 2) return 0;
    board.resize(R);
    for (int i = 0; i < R; ++i) {
        char buf[64];
        scanf("%s", buf);
        board[i] = buf;
    }
    SZ = 1;
    while (SZ < R) SZ <<= 1;
    outCol.resize(2 * SZ);
    stopRow.resize(2 * SZ);
    for (int i = 0; i < SZ; ++i) buildLeaf(i);
    for (int v = SZ - 1; v >= 1; --v) pull(v);
    int N;
    scanf("%d", &N);
    for (int t = 0; t < N; ++t) {
        int c;
        scanf("%d", &c);
        --c;
        int r = stopRow[1][c];
        int cc = outCol[1][c];
        board[r][cc] = 'O';
        updateRow(r);
        if (r > 0) updateRow(r - 1);
    }
    string out;
    out.reserve((size_t)(R + 1) * (C + 1));
    for (int i = 0; i < R; ++i) {
        out += board[i];
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
