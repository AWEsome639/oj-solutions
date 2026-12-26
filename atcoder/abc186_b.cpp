#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int H, W;
    cin >> H >> W;
    vector<vector<int>> A(H, vector<int>(W));
    int min_block = 101; // Since 0 <= A_{i,j} <= 100

    // Read the grid and find the minimum block count
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> A[i][j];
            if (A[i][j] < min_block) min_block = A[i][j];
        }
    }

    // Calculate total blocks to remove
    int total_remove = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            total_remove += (A[i][j] - min_block);
        }
    }

    cout << total_remove << endl;
    return 0;
}
