#include <bits/stdc++.h>
using namespace std;

// Directions for knight moves
const int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
const int dy[8] = {2, 1, -1, -2, -2, -1, 1, 2};

// Precompute minimum moves from (1,1) to all (x,y) with 1 <= x,y <= 1000
// Use BFS from (1,1) and fill a 2D array

const int N = 1001;
int dist[N][N];

void precompute() {
    // Initialize all distances to -1 (unvisited)
    for (int i = 1; i < N; ++i)
        for (int j = 1; j < N; ++j)
            dist[i][j] = -1;
    queue<pair<int, int>> q;
    dist[1][1] = 0;
    q.push({1, 1});
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second;
        q.pop();
        for (int d = 0; d < 8; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx >= 1 && nx < N && ny >= 1 && ny < N && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    precompute();

    int t;
    cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        cout << dist[a][b] << '\n';
    }
    return 0;
}
