#include <bits/stdc++.h>
using namespace std;

// ABC300 C: crosses lie on both diagonals around their center, and no two
// crosses share a corner. For every '#' cell, expand d=1,2,... as long as the
// four diagonal cells at distance d are all '#'. The maximal L>=1 gives a
// cross of size L: all four at d<=L are '#', and by maximality at least one of
// the four cells at d=L+1 is not '#' (outside the grid is treated as '.').
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    cin >> H >> W;
    vector<string> C(H + 2, string(W + 2, '.'));
    for (int i = 1; i <= H; ++i) {
        string s;
        cin >> s;
        for (int j = 1; j <= W; ++j) C[i][j] = s[j - 1];
    }
    const int dx[4] = {1, 1, -1, -1};
    const int dy[4] = {1, -1, 1, -1};
    int N = min(H, W);
    vector<int> S(N + 1, 0);
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            if (C[i][j] != '#') continue;
            int d = 1;
            while (true) {
                bool allHash = true;
                for (int k = 0; k < 4; ++k) {
                    if (C[i + dx[k] * d][j + dy[k] * d] != '#') {
                        allHash = false;
                        break;
                    }
                }
                if (!allHash) break;
                ++d;
            }
            int L = d - 1;
            if (L >= 1) ++S[L];
        }
    }
    for (int n = 1; n <= N; ++n) {
        if (n > 1) cout << ' ';
        cout << S[n];
    }
    cout << '\n';
    return 0;
}
