#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input sizes
    int N, M;
    cin >> N >> M;

    // Read arrays
    vector<int> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < M; ++i) cin >> B[i];

    // Sort both arrays
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    // Two pointers to find minimal difference
    int i = 0, j = 0;
    int ans = INT_MAX;
    while (i < N && j < M) {
        int diff = abs(A[i] - B[j]);
        if (diff < ans) ans = diff;
        // Move the pointer with the smaller value
        if (A[i] < B[j]) {
            ++i;
        } else {
            ++j;
        }
    }

    // Output the answer
    cout << ans << '\n';
    return 0;
}
