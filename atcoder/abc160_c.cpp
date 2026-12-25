#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int K, N;
    cin >> K >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Find the maximum distance between adjacent houses (including wrap-around)
    int max_gap = 0;
    for (int i = 0; i < N - 1; ++i) {
        max_gap = max(max_gap, A[i + 1] - A[i]);
    }
    // Wrap-around gap
    max_gap = max(max_gap, K - (A[N - 1] - A[0]));

    // The minimal distance is total perimeter minus the largest gap
    cout << K - max_gap << endl;

    return 0;
}
