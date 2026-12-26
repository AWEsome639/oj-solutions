#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long X;
    cin >> N >> X;

    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) {
        cin >> A[i] >> B[i];
    }

    long long ans = LLONG_MAX;
    long long cum = 0; // cumulative time to first-clear stages 1..i

    for (int i = 0; i < N; i++) {
        cum += A[i] + B[i];
        long long clears = i + 1; // number of clears so far
        if (clears >= X) {
            ans = min(ans, cum);
        } else {
            long long remaining = X - clears;
            // Option 1: repeat stage i+1 (index i) using only gameplay
            ans = min(ans, cum + remaining * B[i]);
            // Option 2: repeat the best stage among 1..i+1 using only gameplay
            // We track the minimum B seen so far
        }
        // Track minimum B among stages 1..i+1 for future iterations
    }

    // Now handle the case where we first-clear all N stages and then repeat
    // the best stage (minimum B among all stages)
    long long minB = LLONG_MAX;
    for (int i = 0; i < N; i++) {
        minB = min(minB, B[i]);
    }
    if (N < X) {
        long long total = 0;
        for (int i = 0; i < N; i++) {
            total += A[i] + B[i];
        }
        long long remaining = X - N;
        ans = min(ans, total + remaining * minB);
    }

    cout << ans << "\n";
    return 0;
}
