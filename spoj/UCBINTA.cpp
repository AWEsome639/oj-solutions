#include <bits/stdc++.h>
using namespace std;

// UCBINTA - Unknown Sequence
// Recover sequence A from pairwise sums S(i,j) = A[i] + A[j]
// S[i][i] = 0, S[i][j] = S[j][i], all A[i] positive integers

int main() {
    int N;
    cin >> N;
    vector<vector<int>> S(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> S[i][j];

    vector<int> A(N);

    if (N == 2) {
        // S[0][1] = A[0] + A[1], both equal since unique and positive
        A[0] = A[1] = S[0][1] / 2;
    } else {
        // For N >= 3:
        // A[0] = (S[0][1] + S[0][2] - S[1][2]) / 2
        A[0] = (S[0][1] + S[0][2] - S[1][2]) / 2;
        for (int i = 1; i < N; ++i) {
            A[i] = S[0][i] - A[0];
        }
    }

    for (int i = 0; i < N; ++i) {
        cout << A[i] << (i + 1 == N ? '\n' : ' ');
    }
    return 0;
}
