#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    vector<pair<int,int>> ans;
    for (int i = 0; i + 8 < N; ++i) {
        for (int j = 0; j + 8 < M; ++j) {
            bool ok = true;
            // top-left 3x3 black
            for (int r = 0; r < 3; ++r) {
                for (int c = 0; c < 3; ++c) {
                    if (S[i+r][j+c] != '#') ok = false;
                }
            }
            // bottom-right 3x3 black
            for (int r = 6; r < 9; ++r) {
                for (int c = 6; c < 9; ++c) {
                    if (S[i+r][j+c] != '#') ok = false;
                }
            }
            // top-left surrounding 14 cells white
            // cells adjacent to top-left 3x3: rows 0..3, cols 0..3, excluding the 3x3 itself
            for (int r = 0; r <= 3; ++r) {
                for (int c = 0; c <= 3; ++c) {
                    if (r < 3 && c < 3) continue; // inside top-left 3x3
                    if (S[i+r][j+c] != '.') ok = false;
                }
            }
            // bottom-right surrounding 14 cells white
            // cells adjacent to bottom-right 3x3: rows 5..8, cols 5..8, excluding the 3x3 itself
            for (int r = 5; r <= 8; ++r) {
                for (int c = 5; c <= 8; ++c) {
                    if (r >= 6 && c >= 6) continue; // inside bottom-right 3x3
                    if (S[i+r][j+c] != '.') ok = false;
                }
            }
            if (ok) ans.push_back({i+1, j+1});
        }
    }
    for (auto &p : ans) {
        cout << p.first << " " << p.second << "\n";
    }
    return 0;
}
