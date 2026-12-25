#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> s(H);
    for (int i = 0; i < H; ++i) {
        cin >> s[i];
    }

    // For each black cell, check if it has at least one adjacent black cell
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (s[i][j] == '#') {
                bool has_adj = false;
                for (int d = 0; d < 4; ++d) {
                    int ni = i + dx[d];
                    int nj = j + dy[d];
                    if (0 <= ni && ni < H && 0 <= nj && nj < W) {
                        if (s[ni][nj] == '#') {
                            has_adj = true;
                        }
                    }
                }
                if (!has_adj) {
                    cout << "No" << endl;
                    return 0;
                }
            }
        }
    }
    cout << "Yes" << endl;
    return 0;
}
