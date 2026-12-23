#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    for (int tc = 1; tc <= T; ++tc) {
        int R, C;
        string s;
        cin >> R >> C >> s;

        vector<vector<char>> a(R, vector<char>(C));
        int idx = 0;
        for (int i = 0; i < R; ++i) {
            for (int j = 0; j < C; ++j) {
                a[i][j] = s[idx++];
            }
        }

        vector<vector<bool>> visited(R, vector<bool>(C, false));
        string bits;
        bits.reserve(R * C);

        int dr[4] = {0, 1, 0, -1};
        int dc[4] = {1, 0, -1, 0};
        int r = 0, c = 0, dir = 0;

        for (int step = 0; step < R * C; ++step) {
            visited[r][c] = true;
            bits.push_back(a[r][c]);

            int nr = r + dr[dir];
            int nc = c + dc[dir];

            if (nr < 0 || nr >= R || nc < 0 || nc >= C || visited[nr][nc]) {
                dir = (dir + 1) % 4;
                nr = r + dr[dir];
                nc = c + dc[dir];
            }

            r = nr;
            c = nc;
        }

        string message;
        for (int i = 0; i + 5 <= (int)bits.size(); i += 5) {
            int value = 0;
            for (int j = 0; j < 5; ++j) {
                value = value * 2 + (bits[i + j] - '0');
            }

            if (value >= 1 && value <= 26) {
                message.push_back(char('A' + value - 1));
            } else {
                message.push_back(' ');
            }
        }

        while (!message.empty() && message.back() == ' ') {
            message.pop_back();
        }

        cout << tc << ' ' << message << '\n';
    }

    return 0;
}
