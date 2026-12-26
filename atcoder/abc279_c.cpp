#include <bits/stdc++.h>
using namespace std;

// Function to get the columns of a grid as vector<string>
vector<string> get_columns(const vector<string>& grid, int H, int W) {
    vector<string> cols(W, string(H, ' '));
    for (int j = 0; j < W; ++j) {
        for (int i = 0; i < H; ++i) {
            cols[j][i] = grid[i][j];
        }
    }
    return cols;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;
    vector<string> S(H), T(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    for (int i = 0; i < H; ++i) cin >> T[i];

    // Get columns as strings
    vector<string> S_cols = get_columns(S, H, W);
    vector<string> T_cols = get_columns(T, H, W);

    // Sort columns
    sort(S_cols.begin(), S_cols.end());
    sort(T_cols.begin(), T_cols.end());

    // Compare
    if (S_cols == T_cols) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
