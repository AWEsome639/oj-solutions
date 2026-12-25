#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Precompute prefix sums and prefix sums of squares
    // S: prefix sum of A
    // S2: prefix sum of A^2
    vector<long long> S(N + 1, 0);  // S[0] = 0
    vector<long long> S2(N + 1, 0); // S2[0] = 0

    for (int i = 0; i < N; ++i) {
        S[i + 1] = S[i] + A[i];
        S2[i + 1] = S2[i] + A[i] * A[i];
    }

    // Calculate the answer
    long long ans = 0;
    for (int i = 1; i < N; ++i) {
        // For each i (A[i]), sum over j = 0..i-1
        // (A[i] - A[j])^2 = A[i]^2 - 2*A[i]*A[j] + A[j]^2
        // sum_{j=0}^{i-1} (A[i] - A[j])^2
        // = (i) * A[i]^2 - 2*A[i]*S[i] + S2[i]
        long long cnt = i;
        long long Ai = A[i];
        long long term = cnt * Ai * Ai - 2 * Ai * S[i] + S2[i];
        ans += term;
    }

    cout << ans << '\n';
    return 0;
}
