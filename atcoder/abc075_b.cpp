#include <bits/stdc++.h>
using namespace std;

// Directions for 8 adjacent cells
const int dx[8] = {-1,-1,-1,0,0,1,1,1};
const int dy[8] = {-1,0,1,-1,1,-1,0,1};

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }
    vector<string> ans = S;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (S[i][j] == '.') {
                int cnt = 0;
                for (int d = 0; d < 8; ++d) {
                    int ni = i + dx[d];
                    int nj = j + dy[d];
                    if (ni >= 0 && ni < H && nj >= 0 && nj < W) {
                        if (S[ni][nj] == '#') ++cnt;
                    }
                }
                ans[i][j] = char('0' + cnt);
            }
        }
    }
    for (int i = 0; i < H; ++i) {
        cout << ans[i] << '\n';
    }
    return 0;
}
