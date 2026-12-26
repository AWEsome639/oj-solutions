#include <bits/stdc++.h>
using namespace std;

// Maximum number of vertices
const int MAXN = 16;

// Edge weights
int D[MAXN][MAXN];

int main() {
    // Input
    int N;
    cin >> N;
    // Read upper triangle of the matrix
    for (int i = 0; i < N; ++i) {
        for (int j = i+1; j < N; ++j) {
            cin >> D[i][j];
            D[j][i] = D[i][j]; // Since undirected
        }
    }

    // DP[mask]: maximum total weight for subset 'mask'
    // mask: bit i is 1 if vertex i is unused
    int size = 1 << N;
    vector<long long> dp(size, 0);

    // For all masks (subsets of vertices)
    for (int mask = 0; mask < size; ++mask) {
        // Find the first unused vertex
        int first = -1;
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) == 0) {
                first = i;
                break;
            }
        }
        // If all used, continue
        if (first == -1) continue;
        // Try pairing 'first' with all other unused vertices
        for (int j = first + 1; j < N; ++j) {
            if ((mask & (1 << j)) == 0) {
                int new_mask = mask | (1 << first) | (1 << j);
                dp[new_mask] = max(dp[new_mask], dp[mask] + D[first][j]);
            }
        }
    }

    // The answer is the maximum value among all dp[mask]
    long long ans = 0;
    for (int mask = 0; mask < size; ++mask) {
        ans = max(ans, dp[mask]);
    }
    cout << ans << endl;
    return 0;
}
