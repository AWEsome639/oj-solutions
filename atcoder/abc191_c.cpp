#include <bits/stdc++.h>
using namespace std;

// ABC191 C: the black region is a simply connected polygon on the grid.
// At every lattice point look at the 4 cells touching it. The boundary turns
// (a polygon vertex) exactly when the number of black cells among the 4 is
// odd (1 = convex corner, 3 = concave corner). 2 black cells give a straight
// boundary, 0 or 4 are not on the boundary. Count such lattice points.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    auto black = [&](int i, int j) -> int {
        if (i < 0 || i >= H || j < 0 || j >= W) return 0;
        return S[i][j] == '#' ? 1 : 0;
    };
    int ans = 0;
    for (int i = 0; i <= H; ++i) {
        for (int j = 0; j <= W; ++j) {
            int c = black(i - 1, j - 1) + black(i - 1, j) + black(i, j - 1) + black(i, j);
            if (c == 1 || c == 3) ++ans;
        }
    }
    cout << ans << '\n';
    return 0;
}
