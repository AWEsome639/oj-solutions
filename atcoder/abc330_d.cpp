#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    // Precompute number of 'o' in each row and column
    vector<int> row_o(N, 0), col_o(N, 0);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (S[i][j] == 'o') {
                row_o[i]++;
                col_o[j]++;
            }

    // For each cell (i, j) with 'o', count the number of triples where (i, j) is the intersection
    // The other two cells are: (i, k) (same row, k != j, S[i][k] == 'o') and (l, j) (same col, l != i, S[l][j] == 'o')
    // Number of such triples for (i, j): (row_o[i] - 1) * (col_o[j] - 1)
    // Sum over all (i, j) with S[i][j] == 'o'
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (S[i][j] == 'o') {
                ans += 1LL * (row_o[i] - 1) * (col_o[j] - 1);
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
