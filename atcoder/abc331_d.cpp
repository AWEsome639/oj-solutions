#include <bits/stdc++.h>
using namespace std;

// Function to count black cells in a rectangle of size (h x w)
long long count_black(const vector<vector<int>>& sum, int N, long long h, long long w) {
    // Number of full N x N blocks in h and w
    long long full_h = h / N;
    long long full_w = w / N;
    // Remainder rows and columns
    int rem_h = h % N;
    int rem_w = w % N;
    // Total black cells in one N x N block
    long long total_black = sum[N][N];
    // Black cells in full blocks
    long long res = full_h * full_w * total_black;
    // Black cells in remaining rows (full_w blocks wide)
    res += full_w * sum[rem_h][N];
    // Black cells in remaining columns (full_h blocks tall)
    res += full_h * sum[N][rem_w];
    // Black cells in the bottom-right corner (rem_h x rem_w)
    res += sum[rem_h][rem_w];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;
    vector<string> P(N);
    for (int i = 0; i < N; ++i) {
        cin >> P[i];
    }

    // Build prefix sum of black cells in P
    // sum[i][j]: number of black cells in rectangle (0,0) to (i-1,j-1)
    vector<vector<int>> sum(N + 1, vector<int>(N + 1, 0));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int is_black = (P[i][j] == 'B' ? 1 : 0);
            sum[i + 1][j + 1] = sum[i + 1][j] + sum[i][j + 1] - sum[i][j] + is_black;
        }
    }

    while (Q--) {
        long long A, B, C, D;
        cin >> A >> B >> C >> D;
        // The rectangle is from (A,B) to (C,D), inclusive
        // So height = C - A + 1, width = D - B + 1
        long long h = C - A + 1;
        long long w = D - B + 1;

        // The pattern repeats every N rows and N columns
        // The pattern in the rectangle is shifted by (A % N, B % N)
        // So, we need to count black cells in a rectangle of size (h x w)
        // where the pattern starts at (A % N, B % N)

        // To handle the shift, we can rotate the prefix sum accordingly
        // For each cell (i, j) in the rectangle, its color is P[(A + i) % N][(B + j) % N]
        // This is equivalent to taking a rectangle of size (h x w) from a "tiled" pattern
        // starting at (A % N, B % N)

        // We can split the rectangle into up to 4 parts, depending on how it wraps around the N x N pattern

        int row_shift = A % N;
        int col_shift = B % N;

        // The rectangle can be split into up to 4 parts:
        // 1. Top-left: from (row_shift, col_shift) to (N-1, N-1)
        // 2. Top-right: from (row_shift, 0) to (N-1, (col_shift + w - 1) % N)
        // 3. Bottom-left: from (0, col_shift) to ((row_shift + h - 1) % N, N-1)
        // 4. Bottom-right: from (0, 0) to ((row_shift + h - 1) % N, (col_shift + w - 1) % N)

        // But it's easier to use the count_black function, which always starts at (0,0)
        // So, we can use inclusion-exclusion to shift the rectangle

        // The number of black cells in rectangle (A,B)-(C,D) is:
        // count_black(sum, N, C+1, D+1) - count_black(sum, N, A, D+1) - count_black(sum, N, C+1, B) + count_black(sum, N, A, B)

        long long ans = count_black(sum, N, C + 1, D + 1)
                      - count_black(sum, N, A, D + 1)
                      - count_black(sum, N, C + 1, B)
                      + count_black(sum, N, A, B);

        cout << ans << '\n';
    }

    return 0;
}
