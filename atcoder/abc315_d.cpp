#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> G(H);
    for (int i = 0; i < H; ++i) cin >> G[i];

    vector<array<int, 26>> rowCnt(H), colCnt(W);
    for (int i = 0; i < H; ++i) rowCnt[i].fill(0);
    for (int j = 0; j < W; ++j) colCnt[j].fill(0);
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j) {
            int c = G[i][j] - 'a';
            ++rowCnt[i][c];
            ++colCnt[j][c];
        }
    vector<int> rowSize(H, W), colSize(W, H), rowDistinct(H, 0), colDistinct(W, 0);
    for (int i = 0; i < H; ++i) {
        int d = 0;
        for (int c = 0; c < 26; ++c)
            if (rowCnt[i][c]) ++d;
        rowDistinct[i] = d;
    }
    for (int j = 0; j < W; ++j) {
        int d = 0;
        for (int c = 0; c < 26; ++c)
            if (colCnt[j][c]) ++d;
        colDistinct[j] = d;
    }

    vector<unsigned char> alive((size_t)H * W, 1);
    // state: 0 = unmarked, 1 = queued for a round, 2 = processed
    vector<unsigned char> rowState(H, 0), colState(W, 0);
    vector<int> curR, curC, nxtR, nxtC, dirtyR, dirtyC;
    vector<unsigned char> isDirtyR(H, 0), isDirtyC(W, 0);
    for (int i = 0; i < H; ++i)
        if (rowSize[i] >= 2 && rowDistinct[i] == 1) {
            rowState[i] = 1;
            curR.push_back(i);
        }
    for (int j = 0; j < W; ++j)
        if (colSize[j] >= 2 && colDistinct[j] == 1) {
            colState[j] = 1;
            curC.push_back(j);
        }

    long long remaining = 1LL * H * W;
    auto removeCell = [&](int i, int j) {
        if (!alive[(size_t)i * W + j]) return;
        alive[(size_t)i * W + j] = 0;
        --remaining;
        int c = G[i][j] - 'a';
        --rowSize[i];
        if (--rowCnt[i][c] == 0) --rowDistinct[i];
        --colSize[j];
        if (--colCnt[j][c] == 0) --colDistinct[j];
        if (rowState[i] == 0 && !isDirtyR[i]) {
            isDirtyR[i] = 1;
            dirtyR.push_back(i);
        }
        if (colState[j] == 0 && !isDirtyC[j]) {
            isDirtyC[j] = 1;
            dirtyC.push_back(j);
        }
    };

    while (!curR.empty() || !curC.empty()) {
        dirtyR.clear();
        dirtyC.clear();
        // All rows/columns marked at the start of this round are removed together.
        for (int i : curR) {
            if (rowState[i] != 1) continue;
            rowState[i] = 2;
            for (int j = 0; j < W; ++j) removeCell(i, j);
        }
        for (int j : curC) {
            if (colState[j] != 1) continue;
            colState[j] = 2;
            for (int i = 0; i < H; ++i) removeCell(i, j);
        }
        // Only after the whole batch is gone do we mark lines for the next round.
        nxtR.clear();
        nxtC.clear();
        for (int i : dirtyR) {
            isDirtyR[i] = 0;
            if (rowState[i] == 0 && rowSize[i] >= 2 && rowDistinct[i] == 1) {
                rowState[i] = 1;
                nxtR.push_back(i);
            }
        }
        for (int j : dirtyC) {
            isDirtyC[j] = 0;
            if (colState[j] == 0 && colSize[j] >= 2 && colDistinct[j] == 1) {
                colState[j] = 1;
                nxtC.push_back(j);
            }
        }
        curR.swap(nxtR);
        curC.swap(nxtC);
    }
    cout << remaining << '\n';
    return 0;
}
