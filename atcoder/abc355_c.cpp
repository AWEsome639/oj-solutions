#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;

    vector<int> A(T);
    for (int i = 0; i < T; ++i) {
        cin >> A[i];
    }

    // row_cnt[i]: number of marks in row i
    // col_cnt[j]: number of marks in column j
    vector<int> row_cnt(N, 0), col_cnt(N, 0);
    int diag1 = 0, diag2 = 0; // main diagonal, anti-diagonal

    // To avoid marking the same cell twice, but since Ai are unique, we don't need to check

    for (int turn = 0; turn < T; ++turn) {
        int a = A[turn] - 1; // 0-based
        int i = a / N;
        int j = a % N;

        row_cnt[i]++;
        if (row_cnt[i] == N) {
            cout << turn + 1 << '\n';
            return 0;
        }
        col_cnt[j]++;
        if (col_cnt[j] == N) {
            cout << turn + 1 << '\n';
            return 0;
        }
        if (i == j) {
            diag1++;
            if (diag1 == N) {
                cout << turn + 1 << '\n';
                return 0;
            }
        }
        if (i + j == N - 1) {
            diag2++;
            if (diag2 == N) {
                cout << turn + 1 << '\n';
                return 0;
            }
        }
    }

    cout << -1 << '\n';
    return 0;
}
