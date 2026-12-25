#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int N, M, X;
    cin >> N >> M >> X;
    vector<int> C(N);
    vector<vector<int>> A(N, vector<int>(M));
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
        for (int j = 0; j < M; ++j) {
            cin >> A[i][j];
        }
    }

    int ans = INT_MAX;
    // Try all subsets of books
    for (int mask = 1; mask < (1 << N); ++mask) {
        vector<int> level(M, 0);
        int cost = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                cost += C[i];
                for (int j = 0; j < M; ++j) {
                    level[j] += A[i][j];
                }
            }
        }
        bool ok = true;
        for (int j = 0; j < M; ++j) {
            if (level[j] < X) {
                ok = false;
                break;
            }
        }
        if (ok) {
            ans = min(ans, cost);
        }
    }

    if (ans == INT_MAX) cout << -1 << endl;
    else cout << ans << endl;
    return 0;
}
