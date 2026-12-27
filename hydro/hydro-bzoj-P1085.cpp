#include <bits/stdc++.h>
using namespace std;

const int N = 5;
const int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2};
const int dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};

char target[N][N] = {
    {'1','1','1','1','1'},
    {'0','1','1','1','1'},
    {'0','0','*','1','1'},
    {'0','0','0','0','1'},
    {'0','0','0','0','0'}
};

int heuristic(char board[N][N]) {
    int cnt = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (board[i][j] != target[i][j] && board[i][j] != '*')
                ++cnt;
    return cnt;
}

bool dfs(char board[N][N], int blank_x, int blank_y, int depth, int limit, int prev_x, int prev_y) {
    int h = heuristic(board);
    if (h == 0) return true;
    if (depth + h > limit) return false;

    for (int k = 0; k < 8; ++k) {
        int nx = blank_x + dx[k];
        int ny = blank_y + dy[k];
        if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
        if (nx == prev_x && ny == prev_y) continue;

        swap(board[blank_x][blank_y], board[nx][ny]);
        if (dfs(board, nx, ny, depth + 1, limit, blank_x, blank_y)) {
            swap(board[blank_x][blank_y], board[nx][ny]);
            return true;
        }
        swap(board[blank_x][blank_y], board[nx][ny]);
    }
    return false;
}

int solve(char board[N][N], int blank_x, int blank_y) {
    int h = heuristic(board);
    if (h == 0) return 0;
    for (int limit = h; limit <= 15; ++limit) {
        if (dfs(board, blank_x, blank_y, 0, limit, -1, -1))
            return limit;
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        char board[N][N];
        int bx = -1, by = -1;
        for (int i = 0; i < N; ++i) {
            string s;
            cin >> s;
            for (int j = 0; j < N; ++j) {
                board[i][j] = s[j];
                if (s[j] == '*') {
                    bx = i;
                    by = j;
                }
            }
        }
        cout << solve(board, bx, by) << '\n';
    }
    return 0;
}
