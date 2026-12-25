#include <bits/stdc++.h>
// ASCII only comments
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];

    // Directions: 8 directions (dx, dy)
    const int dx[8] = {-1,-1,-1,0,0,1,1,1};
    const int dy[8] = {-1,0,1,-1,1,-1,0,1};

    string target = "snuke";
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            // Try all 8 directions from (i,j)
            for (int d = 0; d < 8; ++d) {
                int x = i, y = j;
                bool ok = true;
                vector<pair<int,int>> pos;
                for (int k = 0; k < 5; ++k) {
                    int nx = i + dx[d]*k;
                    int ny = j + dy[d]*k;
                    if (nx < 0 || nx >= H || ny < 0 || ny >= W) {
                        ok = false;
                        break;
                    }
                    if (S[nx][ny] != target[k]) {
                        ok = false;
                        break;
                    }
                    pos.emplace_back(nx, ny);
                }
                if (ok) {
                    for (auto &p : pos) {
                        // Output is 1-based
                        cout << (p.first+1) << " " << (p.second+1) << endl;
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
