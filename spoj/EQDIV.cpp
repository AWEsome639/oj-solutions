#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        if (n == 0) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        vector<vector<int>> grid(n, vector<int>(n, -1));
        bool valid = true;
        for (int id = 0; id < n - 1; ++id) {
            string line;
            while (true) {
                if (!getline(cin, line)) { line = ""; break; }
                if (!line.empty() && line.back() == '\r') line.pop_back();
                bool allSpace = true;
                for (char ch : line) if (!isspace((unsigned char)ch)) { allSpace = false; break; }
                if (!allSpace) break;
            }
            stringstream ss(line);
            vector<int> nums;
            int x;
            while (ss >> x) nums.push_back(x);
            if ((int)nums.size() < 2 * n) valid = false;
            int take = min((int)nums.size(), 2 * n);
            for (int i = 0; i + 1 < take; i += 2) {
                int r = nums[i] - 1;
                int c = nums[i + 1] - 1;
                if (r < 0 || r >= n || c < 0 || c >= n) {
                    valid = false;
                    continue;
                }
                if (grid[r][c] != -1) valid = false;
                else grid[r][c] = id;
            }
        }
        // last area
        int lastCnt = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == -1) {
                    grid[i][j] = n - 1;
                    lastCnt++;
                }
            }
        }
        if (lastCnt != n) valid = false;
        if (valid) {
            // check connectivity for each area
            int dx[4] = {1, -1, 0, 0};
            int dy[4] = {0, 0, 1, -1};
            for (int id = 0; id < n; ++id) {
                int startR = -1, startC = -1;
                for (int i = 0; i < n && startR == -1; ++i) {
                    for (int j = 0; j < n; ++j) {
                        if (grid[i][j] == id) {
                            startR = i;
                            startC = j;
                            break;
                        }
                    }
                }
                if (startR == -1) {
                    valid = false;
                    break;
                }
                vector<vector<bool>> vis(n, vector<bool>(n, false));
                queue<pair<int,int>> q;
                q.push({startR, startC});
                vis[startR][startC] = true;
                int cnt = 0;
                while (!q.empty()) {
                    auto p = q.front(); q.pop();
                    cnt++;
                    int r = p.first, c = p.second;
                    for (int k = 0; k < 4; ++k) {
                        int nr = r + dx[k];
                        int nc = c + dy[k];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n && !vis[nr][nc] && grid[nr][nc] == id) {
                            vis[nr][nc] = true;
                            q.push({nr, nc});
                        }
                    }
                }
                if (cnt != n) {
                    valid = false;
                    break;
                }
            }
        }
        cout << (valid ? "good" : "wrong") << '\n';
    }
    return 0;
}
