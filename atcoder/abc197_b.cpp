#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W, X, Y;
    cin >> H >> W >> X >> Y;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }
    // Convert to 0-based indices
    int x = X - 1, y = Y - 1;
    int ans = 1; // Count (x, y) itself

    // Left
    for (int j = y - 1; j >= 0; --j) {
        if (S[x][j] == '#') break;
        ++ans;
    }
    // Right
    for (int j = y + 1; j < W; ++j) {
        if (S[x][j] == '#') break;
        ++ans;
    }
    // Up
    for (int i = x - 1; i >= 0; --i) {
        if (S[i][y] == '#') break;
        ++ans;
    }
    // Down
    for (int i = x + 1; i < H; ++i) {
        if (S[i][y] == '#') break;
        ++ans;
    }
    cout << ans << endl;
    return 0;
}
