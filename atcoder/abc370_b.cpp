#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    // A[i][j] is defined for 1 <= j <= i; the other half is mirrored when used
    vector<vector<int>> A(N + 1, vector<int>(N + 1, 0));
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= i; ++j) {
            cin >> A[i][j];
        }
    }

    // Start from element 1, then combine with 1, 2, ..., N in order
    int cur = 1;
    for (int j = 1; j <= N; ++j) {
        if (cur >= j) {
            cur = A[cur][j];
        } else {
            cur = A[j][cur];
        }
    }

    cout << cur << "\n";
    return 0;
}
