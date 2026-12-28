#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    int boardNum = 1;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        vector<unsigned char> state(n * m, 0);
        const unsigned char OCC = 1;
        const unsigned char ATT = 2;
        vector<pair<int,int>> queens, knights, pawns;
        int k;
        cin >> k;
        for (int i = 0; i < k; ++i) {
            int r, c;
            cin >> r >> c;
            --r; --c;
            queens.push_back({r, c});
            state[r * m + c] |= OCC;
        }
        cin >> k;
        for (int i = 0; i < k; ++i) {
            int r, c;
            cin >> r >> c;
            --r; --c;
            knights.push_back({r, c});
            state[r * m + c] |= OCC;
        }
        cin >> k;
        for (int i = 0; i < k; ++i) {
            int r, c;
            cin >> r >> c;
            --r; --c;
            pawns.push_back({r, c});
            state[r * m + c] |= OCC;
        }
        // queen attacks
        int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
        for (auto &q : queens) {
            int r0 = q.first, c0 = q.second;
            for (int d = 0; d < 8; ++d) {
                int r = r0 + dr[d];
                int c = c0 + dc[d];
                while (r >= 0 && r < n && c >= 0 && c < m) {
                    int idx = r * m + c;
                    if (state[idx] & OCC) break;
                    state[idx] |= ATT;
                    r += dr[d];
                    c += dc[d];
                }
            }
        }
        // knight attacks
        int kr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
        int kc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};
        for (auto &kn : knights) {
            int r0 = kn.first, c0 = kn.second;
            for (int d = 0; d < 8; ++d) {
                int r = r0 + kr[d];
                int c = c0 + kc[d];
                if (r >= 0 && r < n && c >= 0 && c < m) {
                    int idx = r * m + c;
                    state[idx] |= ATT;
                }
            }
        }
        int safe = 0;
        for (int i = 0; i < n * m; ++i) {
            if (state[i] == 0) ++safe;
        }
        cout << "Board " << boardNum << " has " << safe << " safe squares.\n";
        ++boardNum;
    }
    return 0;
}
