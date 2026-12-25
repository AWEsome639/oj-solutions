#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input sizes
    int N, M;
    cin >> N >> M;

    vector<int> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int j = 0; j < M; ++j) cin >> B[j];

    // Two pointers to merge A and B, and record positions
    vector<int> posA(N), posB(M);
    int i = 0, j = 0, k = 1; // k is 1-based position in merged array

    while (i < N && j < M) {
        if (A[i] < B[j]) {
            posA[i] = k;
            ++i;
        } else {
            posB[j] = k;
            ++j;
        }
        ++k;
    }
    // Remaining elements in A
    while (i < N) {
        posA[i] = k;
        ++i;
        ++k;
    }
    // Remaining elements in B
    while (j < M) {
        posB[j] = k;
        ++j;
        ++k;
    }

    // Output
    for (int x = 0; x < N; ++x) {
        if (x) cout << ' ';
        cout << posA[x];
    }
    cout << '\n';
    for (int x = 0; x < M; ++x) {
        if (x) cout << ' ';
        cout << posB[x];
    }
    cout << '\n';

    return 0;
}
