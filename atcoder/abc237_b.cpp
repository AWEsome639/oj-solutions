#include <bits/stdc++.h>
using namespace std;

// Transpose a H x W matrix
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    // Read A as a flat vector for efficiency
    vector<vector<int>> A(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> A[i][j];
        }
    }

    // Output the transpose: B is W x H
    for (int j = 0; j < W; ++j) {
        for (int i = 0; i < H; ++i) {
            cout << A[i][j];
            if (i != H - 1) cout << ' ';
        }
        cout << '\n';
    }

    return 0;
}
