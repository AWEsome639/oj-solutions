#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);

    // Find all integer pairs (dx, dy) with dx*dx + dy*dy == M.
    // We store them as moves; BFS will try all of them from each cell.
    vector<pair<int,int>> moves;
    for (int dx = 0; dx * dx <= M; ++dx) {
        int rem = M - dx * dx;
        int dy = (int)(sqrt((double)rem) + 0.5);
        if (dy * dy == rem) {
            if (dx == 0 && dy == 0) continue;
            if (dx == 0) {
                moves.push_back({0, dy});
                moves.push_back({0, -dy});
            } else if (dy == 0) {
                moves.push_back({dx, 0});
                moves.push_back({-dx, 0});
            } else {
                moves.push_back({dx, dy});
                moves.push_back({dx, -dy});
                moves.push_back({-dx, dy});
                moves.push_back({-dx, -dy});
            }
        }
    }

    // BFS from (0,0) (0-indexed) over the N x N grid.
    vector<vector<int>> dist(N, vector<int>(N, -1));
    queue<pair<int,int>> q;
    dist[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        auto cur = q.front(); q.pop();
        int i = cur.first, j = cur.second;
        for (auto &mv : moves) {
            int ni = i + mv.first;
            int nj = j + mv.second;
            if (ni >= 0 && ni < N && nj >= 0 && nj < N && dist[ni][nj] == -1) {
                dist[ni][nj] = dist[i][j] + 1;
                q.push({ni, nj});
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (j) printf(" ");
            printf("%d", dist[i][j]);
        }
        printf("\n");
    }
    return 0;
}
