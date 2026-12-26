#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    long long K;
    cin >> N >> K;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    // dp[0]: can choose A[i] at position i
    // dp[1]: can choose B[i] at position i
    bool dp_a = true, dp_b = true;

    for (int i = 1; i < N; ++i) {
        bool next_a = false, next_b = false;
        // If previous is A[i-1]
        if (dp_a) {
            if (abs(A[i-1] - A[i]) <= K) next_a = true;
            if (abs(A[i-1] - B[i]) <= K) next_b = true;
        }
        // If previous is B[i-1]
        if (dp_b) {
            if (abs(B[i-1] - A[i]) <= K) next_a = true;
            if (abs(B[i-1] - B[i]) <= K) next_b = true;
        }
        dp_a = next_a;
        dp_b = next_b;
        // Early exit if both are false
        if (!dp_a && !dp_b) {
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n";
    return 0;
}
