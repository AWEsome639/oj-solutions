#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; ++i) cin >> grid[i];

    vector<vector<int>> idL(n, vector<int>(m, -1)), idR(n, vector<int>(m, -1));
    int L = 0, R = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '#') continue;
            if ((i + j) % 2 == 0) idL[i][j] = L++;
            else idR[i][j] = R++;
        }
    }
    vector<vector<int>> adj(L), inv(R);
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '#' || (i + j) % 2 != 0) continue;
            int l = idL[i][j];
            for (int d = 0; d < 4; ++d) {
                int ni = i + dx[d], nj = j + dy[d];
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
                if (grid[ni][nj] == '#') continue;
                int r = idR[ni][nj];
                adj[l].push_back(r);
                inv[r].push_back(l);
            }
        }
    }

    vector<int> matchL(L, -1), matchR(R, -1);
    vector<int> vis(R);
    function<bool(int)> dfsMatch = [&](int l) -> bool {
        for (int r : adj[l]) {
            if (vis[r]) continue;
            vis[r] = 1;
            if (matchR[r] == -1 || dfsMatch(matchR[r])) {
                matchR[r] = l;
                matchL[l] = r;
                return true;
            }
        }
        return false;
    };
    for (int l = 0; l < L; ++l) {
        fill(vis.begin(), vis.end(), 0);
        dfsMatch(l);
    }

    vector<char> reachL(L, 0), reachR(R, 0), reachL2(L, 0), reachR2(R, 0);
    function<void(int)> dfs1 = [&](int l) {
        reachL[l] = 1;
        for (int r : adj[l]) {
            if (matchL[l] == r) continue; // free edge
            if (!reachR[r]) {
                reachR[r] = 1;
                if (matchR[r] != -1) dfs1(matchR[r]);
            }
        }
    };
    for (int l = 0; l < L; ++l) if (matchL[l] == -1) dfs1(l);

    function<void(int)> dfs2 = [&](int r) {
        reachR2[r] = 1;
        for (int l : inv[r]) {
            if (matchR[r] == l) continue; // free edge
            if (!reachL2[l]) {
                reachL2[l] = 1;
                if (matchL[l] != -1) dfs2(matchL[l]);
            }
        }
    };
    for (int r = 0; r < R; ++r) if (matchR[r] == -1) dfs2(r);

    vector<pair<int,int>> ans;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '#') continue;
            bool essential;
            if ((i + j) % 2 == 0) {
                int l = idL[i][j];
                essential = (matchL[l] != -1) && !reachL[l];
            } else {
                int r = idR[i][j];
                essential = (matchR[r] != -1) && !reachR2[r];
            }
            if (!essential) ans.push_back({i + 1, j + 1});
        }
    }
    cout << ans.size() << '\n';
    for (auto &p : ans) cout << p.first << ' ' << p.second << '\n';
    return 0;
}
