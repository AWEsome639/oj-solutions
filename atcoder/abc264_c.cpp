#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input for matrix A
    int H1, W1;
    cin >> H1 >> W1;
    vector<vector<int>> A(H1, vector<int>(W1));
    for (int i = 0; i < H1; ++i)
        for (int j = 0; j < W1; ++j)
            cin >> A[i][j];

    // Input for matrix B
    int H2, W2;
    cin >> H2 >> W2;
    vector<vector<int>> B(H2, vector<int>(W2));
    for (int i = 0; i < H2; ++i)
        for (int j = 0; j < W2; ++j)
            cin >> B[i][j];

    // Enumerate all subsets of rows and columns
    // that have exactly H2 rows and W2 columns
    // For rows: choose H2 out of H1
    // For cols: choose W2 out of W1
    bool found = false;
    // rows_mask: bitmask of H1 bits, select H2 bits
    for (int rows_mask = 0; rows_mask < (1 << H1); ++rows_mask) {
        if (__builtin_popcount(rows_mask) != H2) continue;
        // cols_mask: bitmask of W1 bits, select W2 bits
        for (int cols_mask = 0; cols_mask < (1 << W1); ++cols_mask) {
            if (__builtin_popcount(cols_mask) != W2) continue;
            // Extract submatrix
            vector<int> rows, cols;
            for (int i = 0; i < H1; ++i)
                if (rows_mask & (1 << i)) rows.push_back(i);
            for (int j = 0; j < W1; ++j)
                if (cols_mask & (1 << j)) cols.push_back(j);
            // Compare with B
            bool ok = true;
            for (int i = 0; i < H2 && ok; ++i)
                for (int j = 0; j < W2 && ok; ++j)
                    if (A[rows[i]][cols[j]] != B[i][j])
                        ok = false;
            if (ok) {
                found = true;
                break;
            }
        }
        if (found) break;
    }
    cout << (found ? "Yes" : "No") << endl;
    return 0;
}
