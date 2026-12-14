#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> R;      // 1 blocked, 0 on some path
vector<int> diag;          // count of R=0 cells on diagonal i+j
queue<pair<int,int>> q;
void trySet(int x, int y) {
    if (x < 1 || x > N || y < 1 || y > M) return;
    if (R[x][y] == 1) return;
    if (x == 1 && y == 1) return;          // start/end are never dead cells
    if (x == N && y == M) return;
    // out of bounds means no usable cell that way, exactly like a blocked neighbour.
    // The old code used (x > 1 && R[x-1][y] == 1), treating the four borders as usable,
    // so border dead cells were never cascaded away (found by brute-force comparison).
    bool up    = (x == 1) || R[x-1][y] == 1;
    bool left  = (y == 1) || R[x][y-1] == 1;
    bool down  = (x == N) || R[x+1][y] == 1;
    bool right = (y == M) || R[x][y+1] == 1;
    bool cantStart = up && left;
    bool cantEnd = down && right;
    if (cantStart || cantEnd) {
        R[x][y] = 1;
        --diag[x + y];
        q.push({x, y});
    }
}

int main() {
    scanf("%d %d", &N, &M);
    R.assign(N + 2, vector<int>(M + 2, 0));
    vector<vector<int>> f(N + 2, vector<int>(M + 2, 0));
    vector<vector<int>> g(N + 2, vector<int>(M + 2, 0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j) {
            int c; scanf("%d", &c);
            if (c == 1) R[i][j] = 1;
        }
    f[1][1] = (R[1][1] == 0);
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j) {
            if (R[i][j]) continue;
            if (i == 1 && j == 1) continue;
            f[i][j] = ((i > 1 && f[i-1][j]) || (j > 1 && f[i][j-1]));
        }
    g[N][M] = (R[N][M] == 0);
    for (int i = N; i >= 1; --i)
        for (int j = M; j >= 1; --j) {
            if (R[i][j]) continue;
            if (i == N && j == M) continue;
            g[i][j] = ((i < N && g[i+1][j]) || (j < M && g[i][j+1]));
        }
    diag.assign(N + M + 2, 0);
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j) {
            if (R[i][j] == 0 && f[i][j] && g[i][j]) {
                // on some path, stays 0
            } else {
                R[i][j] = 1;
            }
            if (R[i][j] == 0) ++diag[i + j];
            else q.push({i, j});
        }
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second; q.pop();
        trySet(x-1, y); trySet(x+1, y);
        trySet(x, y-1); trySet(x, y+1);
    }
    int Q; scanf("%d", &Q);
    while (Q--) {
        int X, Y; scanf("%d %d", &X, &Y);
        if (R[X][Y] == 1) {
            printf("1\n");
            continue;
        }
        if (diag[X + Y] >= 2) {
            printf("1\n");
            R[X][Y] = 1;
            --diag[X + Y];
            q.push({X, Y});
            while (!q.empty()) {
                int x = q.front().first, y = q.front().second; q.pop();
                trySet(x-1, y); trySet(x+1, y);
                trySet(x, y-1); trySet(x, y+1);
            }
        } else {
            printf("0\n");
        }
    }
    return 0;
}
// Time: O(NM + Q), Memory: O(NM)
