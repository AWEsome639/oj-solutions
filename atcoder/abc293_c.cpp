#include <bits/stdc++.h>
using namespace std;

// H: number of rows, W: number of columns
int H, W;
// A: grid of integers
int A[10][10];
// answer: number of happy paths
int answer = 0;

// DFS function to enumerate all paths
// i, j: current position (row, col)
// used: set of integers already visited on the path
void dfs(int i, int j, set<int>& used) {
    // If current cell's value is already used, path is invalid
    if (used.count(A[i][j])) return;
    // Add current cell's value to used set
    used.insert(A[i][j]);
    // If reached bottom-right cell, increment answer
    if (i == H - 1 && j == W - 1) {
        answer++;
    } else {
        // Move right if possible
        if (j + 1 < W) dfs(i, j + 1, used);
        // Move down if possible
        if (i + 1 < H) dfs(i + 1, j, used);
    }
    // Backtrack: remove current cell's value from used set
    used.erase(A[i][j]);
}

int main() {
    // Read input
    cin >> H >> W;
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            cin >> A[i][j];
    // Start DFS from (0,0) with empty set
    set<int> used;
    dfs(0, 0, used);
    // Output the answer
    cout << answer << endl;
    return 0;
}
