#include <bits/stdc++.h>
using namespace std;

// ABC364 B: execute grid moves; ignore moves leaving the grid or entering '#'.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W, si, sj;
    cin >> H >> W >> si >> sj;
    vector<string> C(H);
    for (int i = 0; i < H; ++i) cin >> C[i];
    string X;
    cin >> X;
    int x = si - 1, y = sj - 1;
    for (char ch : X) {
        int nx = x, ny = y;
        if (ch == 'L') --ny;
        else if (ch == 'R') ++ny;
        else if (ch == 'U') --nx;
        else if (ch == 'D') ++nx;
        if (0 <= nx && nx < H && 0 <= ny && ny < W && C[nx][ny] == '.') {
            x = nx;
            y = ny;
        }
    }
    cout << x + 1 << ' ' << y + 1 << '\n';
    return 0;
}
