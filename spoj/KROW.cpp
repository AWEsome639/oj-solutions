#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int L;
    cin >> L;
    int winsX = 0, winsO = 0;

    const int dr[4] = {0, 1, 1, 1};
    const int dc[4] = {1, 0, 1, -1};

    while (L--) {
        int M, N, K;
        cin >> M >> N >> K;
        vector<string> grid(N);
        for (int i = 0; i < N; ++i) {
            cin >> grid[i];
        }

        bool xWin = false, oWin = false;

        for (int r = 0; r < N && !xWin && !oWin; ++r) {
            for (int c = 0; c < M && !xWin && !oWin; ++c) {
                char ch = grid[r][c];
                if (ch == '.') continue;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d] * (K - 1);
                    int nc = c + dc[d] * (K - 1);
                    if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                    bool ok = true;
                    for (int step = 0; step < K; ++step) {
                        int rr = r + dr[d] * step;
                        int cc = c + dc[d] * step;
                        if (grid[rr][cc] != ch) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        if (ch == 'x') xWin = true;
                        else if (ch == 'o') oWin = true;
                    }
                }
            }
        }

        if (xWin) winsX++;
        else if (oWin) winsO++;
    }

    cout << winsX << ":" << winsO << "\n";
    return 0;
}
