#include <bits/stdc++.h>
using namespace std;

// Function to compute the maximal possible score
int max_score(int n, int m) {
    // If either dimension is zero, there are no cells
    if (n == 0 || m == 0) return 0;

    // Total number of cells
    int total_cells = n * m;

    // Each edge between two adjacent cells can contribute at most 1 to the score
    // Each such edge will be counted exactly once in the total score
    // Number of horizontal edges: (n) rows, (m-1) edges per row
    // Number of vertical edges: (m) columns, (n-1) edges per column
    int horizontal_edges = n * (m - 1);
    int vertical_edges = m * (n - 1);

    return horizontal_edges + vertical_edges;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        cout << max_score(n, m) << '\n';
    }
    return 0;
}
