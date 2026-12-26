#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> g(N, vector<int>(N, 0));
    // Takahashi ('T') is placed at the center (N/2, N/2); the dragon parts
    // 1..N^2-1 occupy every other cell. Starting part 1 at (0,0) and filling
    // a clockwise spiral skips the center, and each new number is adjacent to
    // the previous one (staying on the current cell until the center becomes
    // the last remaining cell). Part 1 is NOT required to be at the center.
    const int dx[4] = {0, 1, 0, -1};
    const int dy[4] = {1, 0, -1, 0};
    int x = 0, y = 0, dir = 0;
    int total = N * N - 1;
    for (int v = 1; v <= total; ++v) {
        g[x][y] = v;
        if (v == total) break;
        int nx = x + dx[dir], ny = y + dy[dir];
        if (nx < 0 || nx >= N || ny < 0 || ny >= N || g[nx][ny] != 0 ||
            (nx == N / 2 && ny == N / 2)) {
            dir = (dir + 1) % 4;
            nx = x + dx[dir];
            ny = y + dy[dir];
        }
        x = nx;
        y = ny;
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (j) cout << ' ';
            if (i == N / 2 && j == N / 2)
                cout << 'T';
            else
                cout << g[i][j];
        }
        cout << '\n';
    }
    return 0;
}
