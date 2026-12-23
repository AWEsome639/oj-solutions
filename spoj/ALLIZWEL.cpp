#include <bits/stdc++.h>
using namespace std;

const string target = "ALLIZZWELL";
int rows, cols;
vector<string> board;
bool used[105][105];

bool dfs(int r, int c, int pos) {
    if (pos == 9) return true;

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;

            int nr = r + dr;
            int nc = c + dc;

            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (used[nr][nc]) continue;
            if (board[nr][nc] != target[pos + 1]) continue;

            used[nr][nc] = true;
            if (dfs(nr, nc, pos + 1)) return true;
            used[nr][nc] = false;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        cin >> rows >> cols;

        board.assign(rows, string());
        for (int i = 0; i < rows; ++i) {
            cin >> board[i];
        }

        int cnt[256] = {};
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                ++cnt[(unsigned char)board[i][j]];
            }
        }

        int need[256] = {};
        for (char ch : target) {
            ++need[(unsigned char)ch];
        }

        bool possible = true;
        for (int ch = 0; ch < 256; ++ch) {
            if (cnt[ch] < need[ch]) {
                possible = false;
                break;
            }
        }

        if (!possible) {
            cout << "NO\n";
            continue;
        }

        memset(used, 0, sizeof(used));

        bool found = false;
        for (int i = 0; i < rows && !found; ++i) {
            for (int j = 0; j < cols && !found; ++j) {
                if (board[i][j] != 'A') continue;

                used[i][j] = true;
                if (dfs(i, j, 0)) {
                    found = true;
                }
                used[i][j] = false;
            }
        }

        cout << (found ? "YES\n" : "NO\n");
    }

    return 0;
}
