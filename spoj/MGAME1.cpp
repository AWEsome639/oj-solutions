#include <bits/stdc++.h>
using namespace std;
static int foodVal(char ch) {
    if (ch == 'H' || ch == 'C') return 1;
    if (ch == 'F' || ch == 'S') return 3;
    if (ch == 'I' || ch == 'B') return 5;
    return 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int R, C;
    while (cin >> R >> C) {
        vector<string> board(R);
        for (int i = 0; i < R; i++) cin >> board[i];
        int Nq; cin >> Nq;
        vector<pair<int,int>> qs(Nq);
        for (int i = 0; i < Nq; i++) {
            cin >> qs[i].first >> qs[i].second;
            qs[i].first--; qs[i].second--;
        }
        int MAXD = 5 * (R + C) + 20;
        int W = 2 * MAXD + 1;
        int cells = R * C;
        vector<unsigned char> win((size_t)cells * W, 0);
        auto baseOf = [&](int idx) -> unsigned char* {
            return win.data() + (size_t)idx * W;
        };
        for (int r = R - 1; r >= 0; r--) {
            for (int c = C - 1; c >= 0; c--) {
                if (board[r][c] == '#') continue;
                int idx = r * C + c;
                unsigned char* cur = baseOf(idx);
                vector<pair<int,int>> moves; // target idx, gain
                const int dr[3] = {1, 0, 1};
                const int dc[3] = {0, 1, 1};
                for (int k = 0; k < 3; k++) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < R && nc < C && board[nr][nc] != '#') {
                        moves.push_back({nr * C + nc, foodVal(board[nr][nc])});
                    }
                }
                if (moves.empty()) {
                    for (int di = 0; di < W; di++) cur[di] = ((di - MAXD) > 0) ? 1 : 0;
                } else {
                    vector<unsigned char*> targets;
                    vector<int> gains;
                    for (auto &mv : moves) {
                        targets.push_back(baseOf(mv.first));
                        gains.push_back(mv.second);
                    }
                    int numM = (int)moves.size();
                    for (int di = 0; di < W; di++) {
                        int d = di - MAXD;
                        bool w = false;
                        for (int k = 0; k < numM; k++) {
                            int nd = -(d + gains[k]);
                            bool oppWin;
                            if (nd > MAXD) oppWin = true;
                            else if (nd < -MAXD) oppWin = false;
                            else oppWin = targets[k][nd + MAXD] != 0;
                            if (!oppWin) { w = true; break; }
                        }
                        cur[di] = w ? 1 : 0;
                    }
                }
            }
        }
        for (int i = 0; i < Nq; i++) {
            int r = qs[i].first, c = qs[i].second;
            if (r < 0 || r >= R || c < 0 || c >= C || board[r][c] == '#') {
                cout << "DAVE\n"; continue;
            }
            unsigned char* cur = baseOf(r * C + c);
            cout << (cur[MAXD] ? "HAL\n" : "DAVE\n");
        }
    }
    return 0;
}
