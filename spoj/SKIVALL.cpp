#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    if (!(cin >> R >> C)) return 0;
    vector<vector<int>> grid(R, vector<int>(C));
    vector<tuple<int,int,int>> cells;
    cells.reserve(R * C);
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            cin >> grid[i][j];
            cells.push_back({grid[i][j], i, j});
        }
    sort(cells.begin(), cells.end());
    int V = R * C;
    vector<int> rr(V), cc(V);
    for (int i = 0; i < V; i++) {
        rr[i] = get<1>(cells[i]);
        cc[i] = get<2>(cells[i]);
    }
    vector<vector<int>> lowerAdj(V);
    const int dr[4] = {1, 0, -1, 0};
    const int dc[4] = {0, 1, 0, -1};
    for (int i = 0; i < V; i++) {
        int r = rr[i], c = cc[i];
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] < grid[r][c]) {
                // index of neighbor: find via mapping
                // build map index array first
            }
        }
    }
    vector<vector<int>> idx(R, vector<int>(C));
    for (int i = 0; i < V; i++) idx[rr[i]][cc[i]] = i;
    for (int i = 0; i < V; i++) {
        int r = rr[i], c = cc[i];
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (grid[nr][nc] < grid[r][c]) lowerAdj[i].push_back(idx[nr][nc]);
        }
    }
    const int NEG = -1000000;
    vector<int> dp((size_t)V * V, NEG);
    vector<unsigned short> pred((size_t)V * V, 0);
    auto id = [V](int i, int j) -> size_t { return (size_t)i * V + j; };
    int bestLen = 1, besti = 0, bestj = 0;
    for (int i = 0; i < V; i++) {
        dp[id(i, i)] = 1;
        for (int j = i + 1; j < V; j++) {
            int best = NEG;
            unsigned short bestPre = 0;
            for (int k : lowerAdj[j]) {
                int a = min(i, k), b = max(i, k);
                int val = dp[id(a, b)];
                if (val + 1 > best) {
                    best = val + 1;
                    bestPre = (unsigned short)k;
                }
            }
            if (best > NEG / 2) {
                dp[id(i, j)] = best;
                pred[id(i, j)] = bestPre;
                if (best > bestLen) {
                    bestLen = best;
                    besti = i;
                    bestj = j;
                }
            }
        }
    }
    cout << bestLen << "\n";
    // reconstruct
    vector<pair<int,int>> p1, p2;
    p1.push_back({rr[besti], cc[besti]});
    p2.push_back({rr[bestj], cc[bestj]});
    int bi = besti, bj = bestj;
    while (bi != bj) {
        if (bi > bj) {
            swap(bi, bj);
            swap(p1, p2);
        }
        int k = pred[id(bi, bj)];
        bj = k;
        p2.push_back({rr[bj], cc[bj]});
    }
    // p1 last and p2 last should be same vertex (valley)
    for (auto &p : p1) cout << p.first + 1 << " " << p.second + 1 << "\n";
    for (int t = (int)p2.size() - 2; t >= 0; t--)
        cout << p2[t].first + 1 << " " << p2[t].second + 1 << "\n";
    return 0;
}
