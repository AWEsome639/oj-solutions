#include <bits/stdc++.h>
using namespace std;

// Directions: right and down
const int dr[2] = {0, 1};
const int dc[2] = {1, 0};

// Domino id: for unordered pair (a,b), 0<=a<=b<=6
inline int domino_id(int a, int b) {
    if (a > b) swap(a, b);
    return a * 7 - a * (a - 1) / 2 + (b - a);
}

// Backtracking function
int dfs(int r, int c, vector<vector<int>> &grid, vector<vector<bool>> &used, vector<bool> &domino_used) {
    // Find next unused cell
    int N = 7, M = 8;
    while (r < N && used[r][c]) {
        if (++c == M) c = 0, ++r;
    }
    if (r == N) return 1; // All cells covered

    int res = 0;
    for (int d = 0; d < 2; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < N && nc < M && !used[nr][nc]) {
            int a = grid[r][c], b = grid[nr][nc];
            int did = domino_id(a, b);
            if (!domino_used[did]) {
                // Place domino
                used[r][c] = used[nr][nc] = true;
                domino_used[did] = true;
                res += dfs(r, c, grid, used, domino_used);
                domino_used[did] = false;
                used[r][c] = used[nr][nc] = false;
            }
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        vector<vector<int>> grid(7, vector<int>(8));
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 8; ++j)
                cin >> grid[i][j];
        vector<vector<bool>> used(7, vector<bool>(8, false));
        vector<bool> domino_used(28, false);
        cout << dfs(0, 0, grid, used, domino_used) << '\n';
    }
    return 0;
}
