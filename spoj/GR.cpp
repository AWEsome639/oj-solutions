#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    int N;
    long long T;
    cin >> N >> T;
    int k = T % 4;

    // Prepare the rotated matrix
    vector<vector<int>> mat(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            int val;
            // Compute original position (oi, oj) for (i, j) after k rotations
            int oi, oj;
            if (k == 0) {
                oi = i; oj = j;
            } else if (k == 1) {
                oi = N - 1 - j; oj = i;
            } else if (k == 2) {
                oi = N - 1 - i; oj = N - 1 - j;
            } else { // k == 3
                oi = j; oj = N - 1 - i;
            }
            val = oi * N + oj + 1;
            mat[i][j] = val;
        }

    // Calculate sums
    int sum_top = 0, sum_bottom = 0, sum_left = 0, sum_right = 0;
    for (int j = 0; j < N; ++j) sum_top += mat[0][j];
    for (int j = 0; j < N; ++j) sum_bottom += mat[N-1][j];
    for (int i = 0; i < N; ++i) sum_left += mat[i][0];
    for (int i = 0; i < N; ++i) sum_right += mat[i][N-1];

    // Find winner
    vector<pair<int, string>> scores = {
        {sum_top, "Ameen"},
        {sum_bottom, "Atef"},
        {sum_left, "Sameh"},
        {sum_right, "Shafeek"}
    };
    sort(scores.rbegin(), scores.rend());
    cout << scores[0].second << '\n';

    // Output matrix
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cout << mat[i][j];
            if (j != N-1) cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}
