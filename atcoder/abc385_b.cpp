#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W, X, Y;
    if (!(cin >> H >> W >> X >> Y)) return 0;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    string T;
    cin >> T;
    int x = X - 1, y = Y - 1;
    vector<vector<char>> seen(H, vector<char>(W, 0));
    int cnt = 0;
    if (S[x][y] == '@') { seen[x][y] = 1; ++cnt; }
    for (char c : T) {
        int nx = x, ny = y;
        if (c == 'U') --nx;
        else if (c == 'D') ++nx;
        else if (c == 'L') --ny;
        else if (c == 'R') ++ny;
        if (nx >= 0 && nx < H && ny >= 0 && ny < W && S[nx][ny] != '#') {
            x = nx; y = ny;
            if (S[x][y] == '@' && !seen[x][y]) { seen[x][y] = 1; ++cnt; }
        }
    }
    cout << (x + 1) << " " << (y + 1) << " " << cnt << "\n";
    return 0;
}
