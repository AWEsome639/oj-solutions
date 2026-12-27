#include <bits/stdc++.h>
using namespace std;

// Directions: 8 directions (dx, dy)
const int dx[8] = {-1,-1,-1,0,0,1,1,1};
const int dy[8] = {-1,0,1,-1,1,-1,0,1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<vector<int>> grid(N, vector<int>(M));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < M; ++j)
                cin >> grid[i][j];

        // For each university, mark if it has at least two teams in adjacent cells
        // Use a set to avoid duplicates
        set<int> bad_universities;

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                int u = grid[i][j];
                if (u == -1) continue;
                // Check all 8 neighbors
                for (int d = 0; d < 8; ++d) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni < 0 || ni >= N || nj < 0 || nj >= M) continue;
                    if (grid[ni][nj] == u) {
                        bad_universities.insert(u);
                        break; // No need to check more neighbors for this cell
                    }
                }
            }
        }
        cout << bad_universities.size() << '\n';
    }
    return 0;
}
