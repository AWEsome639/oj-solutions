#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;
    vector<string> grid(R);
    for (int i = 0; i < R; ++i) cin >> grid[i];

    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) cin >> h[i];

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int turn = 0; turn < N; ++turn) {
        int height = h[turn];
        int row = R - height;
        bool fromLeft = (turn % 2 == 0);

        int col = -1;
        if (fromLeft) {
            for (int c = 0; c < C; ++c) {
                if (grid[row][c] == 'x') {
                    col = c;
                    break;
                }
            }
        } else {
            for (int c = C - 1; c >= 0; --c) {
                if (grid[row][c] == 'x') {
                    col = c;
                    break;
                }
            }
        }

        if (col != -1) {
            grid[row][col] = '.';
        }

        // gravity loop
        while (true) {
            vector<vector<int>> comp(R, vector<int>(C, -1));
            int compId = 0;
            vector<vector<pair<int,int>>> cells;
            for (int r = 0; r < R; ++r) {
                for (int c = 0; c < C; ++c) {
                    if (grid[r][c] == 'x' && comp[r][c] == -1) {
                        vector<pair<int,int>> cur;
                        queue<pair<int,int>> q;
                        q.push({r, c});
                        comp[r][c] = compId;
                        cur.push_back({r, c});
                        while (!q.empty()) {
                            auto [cr, cc] = q.front(); q.pop();
                            for (int d = 0; d < 4; ++d) {
                                int nr = cr + dr[d];
                                int nc = cc + dc[d];
                                if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                                    grid[nr][nc] == 'x' && comp[nr][nc] == -1) {
                                    comp[nr][nc] = compId;
                                    q.push({nr, nc});
                                    cur.push_back({nr, nc});
                                }
                            }
                        }
                        cells.push_back(cur);
                        compId++;
                    }
                }
            }

            int floating = -1;
            for (int i = 0; i < (int)cells.size(); ++i) {
                bool touchesBottom = false;
                for (auto &p : cells[i]) {
                    if (p.first == R - 1) {
                        touchesBottom = true;
                        break;
                    }
                }
                if (!touchesBottom) {
                    floating = i;
                    break;
                }
            }

            if (floating == -1) break;

            // rigid fall: drop the whole component as far as possible
            vector<vector<bool>> inComp(R, vector<bool>(C, false));
            for (auto &p : cells[floating]) inComp[p.first][p.second] = true;
            int drop = R;
            for (auto &p : cells[floating]) {
                int r = p.first, c = p.second;
                int nr = r + 1;
                while (nr < R && !(grid[nr][c] == 'x' && !inComp[nr][c])) ++nr;
                drop = min(drop, nr - r - 1);
            }
            // clear component
            for (auto &p : cells[floating]) grid[p.first][p.second] = '.';
            // place shifted down by drop
            for (auto &p : cells[floating]) grid[p.first + drop][p.second] = 'x';
        }
    }

    for (int i = 0; i < R; ++i) {
        cout << grid[i] << '\n';
    }

    return 0;
}
