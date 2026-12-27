#include <bits/stdc++.h>
using namespace std;

// Knight moves: (dr, dc)
const int dr[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
const int dc[8] = {1, 2, 2, 1, -1, -2, -2, -1};

// Convert (row, col) to square name, e.g. (0,0) -> "A1"
string square_name(int row, int col) {
    return string(1, 'A' + col) + to_string(row + 1);
}

// Try to find lex smallest knight's tour path for X rows, Y cols
// Returns empty string if impossible, else the path string
string knight_tour(int X, int Y) {
    int N = X * Y;
    vector<vector<bool>> vis(X, vector<bool>(Y, false));
    vector<pair<int,int>> path;
    string answer;

    // DFS from (r, c), depth is number of squares visited so far
    function<bool(int,int,int)> dfs = [&](int r, int c, int depth) {
        vis[r][c] = true;
        path.emplace_back(r, c);
        if (depth == N) {
            // Build answer string
            string res;
            for (auto &p : path) res += square_name(p.first, p.second);
            answer = res;
            return true;
        }
        // Gather all possible next moves, sort lex by (col, row)
        vector<pair<int,int>> moves;
        for (int d = 0; d < 8; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < X && nc >= 0 && nc < Y && !vis[nr][nc]) {
                moves.emplace_back(nr, nc);
            }
        }
        sort(moves.begin(), moves.end(), [&](const pair<int,int> &a, const pair<int,int> &b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        });
        for (auto &mv : moves) {
            if (dfs(mv.first, mv.second, depth + 1)) return true;
        }
        vis[r][c] = false;
        path.pop_back();
        return false;
    };

    // Try all starting positions in lex order (col, row)
    vector<pair<int,int>> starts;
    for (int c = 0; c < Y; ++c)
        for (int r = 0; r < X; ++r)
            starts.emplace_back(r, c);
    sort(starts.begin(), starts.end(), [&](const pair<int,int> &a, const pair<int,int> &b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    for (auto &st : starts) {
        fill(vis.begin(), vis.end(), vector<bool>(Y, false));
        path.clear();
        if (dfs(st.first, st.second, 1)) return answer;
    }
    return "-1";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int X, Y;
        cin >> X >> Y;
        cout << knight_tour(X, Y) << '\n';
    }
    return 0;
}
