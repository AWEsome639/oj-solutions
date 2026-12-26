#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read input
    int N, M;
    cin >> N >> M;
    vector<long long> A(N + 1); // 1-based indexing
    for (int i = 1; i <= N; ++i) {
        cin >> A[i];
    }

    // Precompute prefix sums and weighted prefix sums
    // S[i] = A[1] + ... + A[i]
    // W[i] = 1*A[1] + 2*A[2] + ... + i*A[i]
    vector<long long> S(N + 1, 0), W(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        S[i] = S[i - 1] + A[i];
        W[i] = W[i - 1] + i * A[i];
    }

    long long ans = LLONG_MIN;
    // For each subarray of length M, compute the weighted sum
    for (int l = 1; l <= N - M + 1; ++l) {
        int r = l + M - 1;
        // sum = (W[r] - W[l-1]) - (l-1)*(S[r] - S[l-1])
        long long sum = (W[r] - W[l - 1]) - (long long)(l - 1) * (S[r] - S[l - 1]);
        if (sum > ans) ans = sum;
    }

    cout << ans << '\n';
    return 0;
}
