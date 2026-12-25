#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input N (number of balls), K (number of colors)
    int N, K;
    cin >> N >> K;

    // If there is only one ball, we can paint it in any of the K colors
    if (N == 1) {
        cout << K << endl;
        return 0;
    }

    // For the first ball: K choices
    // For each subsequent ball: (K-1) choices (must differ from previous)
    // Total ways: K * (K-1)^(N-1)
    long long ans = K;
    for (int i = 1; i < N; ++i) {
        ans *= (K - 1);
        // Since the answer is guaranteed to fit in 32 bits, no need to mod
    }
    cout << ans << endl;
    return 0;
}
