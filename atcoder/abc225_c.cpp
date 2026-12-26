#include <bits/stdc++.h>
using namespace std;

// Check if B is a rectangular part of A as described
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> B(N, vector<int>(M));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            cin >> B[i][j];

    // The first element B[0][0] is at position (i0, j0) in A
    // A(i0, j0) = (i0-1)*7 + j0 = B[0][0]
    // So, i0 = (B[0][0] - 1) / 7 + 1
    //     j0 = (B[0][0] - 1) % 7 + 1

    int first = B[0][0];
    int i0 = (first - 1) / 7 + 1;
    int j0 = (first - 1) % 7 + 1;

    // Check if the submatrix fits in the 7 columns
    if (j0 + M - 1 > 7) {
        cout << "No\n";
        return 0;
    }

    // Now, check all elements
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            // The value at (i0 + i, j0 + j) in A is:
            // ((i0 + i - 1) * 7 + (j0 + j))
            int expected = (i0 + i - 1) * 7 + (j0 + j);
            if (B[i][j] != expected) {
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
    return 0;
}
