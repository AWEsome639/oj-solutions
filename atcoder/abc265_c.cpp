#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> G(H);
    for (int i = 0; i < H; ++i) cin >> G[i];
    vector<vector<char>> vis(H, vector<char>(W, 0));
    int i = 0, j = 0;
    while (true) {
        if (vis[i][j]) { cout << -1 << "\n"; return 0; }
        vis[i][j] = 1;
        char c = G[i][j];
        int ni = i, nj = j;
        if (c == 'U') --ni;
        else if (c == 'D') ++ni;
        else if (c == 'L') --nj;
        else ++nj;
        if (ni < 0 || ni >= H || nj < 0 || nj >= W) {
            cout << i + 1 << " " << j + 1 << "\n";
            return 0;
        }
        i = ni; j = nj;
    }
}
