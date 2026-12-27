#include <bits/stdc++.h>
// TUTBFS - Grid BFS max distance
// BFS in 8 directions from (0,0), find max shortest-path distance

using namespace std;

const int dx[8] = {-1,-1,-1,0,0,1,1,1};
const int dy[8] = {-1,0,1,-1,1,-1,0,1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<string> grid(N);
        for (int i = 0; i < N; ++i) {
            cin >> grid[i];
        }
        vector<vector<int>> dist(N, vector<int>(M, -1));
        queue<pair<int,int>> q;
        dist[0][0] = 0;
        q.push({0,0});
        int maxd = 0;
        while (!q.empty()) {
            int x = q.front().first, y = q.front().second;
            q.pop();
            for (int d = 0; d < 8; ++d) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx >= 0 && nx < N && ny >= 0 && ny < M) {
                    if (grid[nx][ny] == '.' && dist[nx][ny] == -1) {
                        dist[nx][ny] = dist[x][y] + 1;
                        maxd = max(maxd, dist[nx][ny]);
                        q.push({nx, ny});
                    }
                }
            }
        }
        cout << maxd << '\n';
    }
    return 0;
}
