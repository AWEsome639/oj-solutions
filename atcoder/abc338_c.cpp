#include <bits/stdc++.h>
using namespace std;

// Helper function to compute floor division
long long floordiv(long long a, long long b) {
    if (b == 0) return LLONG_MAX;
    return a / b;
}

int main() {
    // Input
    int N;
    cin >> N;
    vector<long long> Q(N), A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> Q[i];
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];

    // Compute the maximum possible servings of A and B alone
    long long max_a = LLONG_MAX, max_b = LLONG_MAX;
    for (int i = 0; i < N; ++i) {
        if (A[i] > 0) max_a = min(max_a, Q[i] / A[i]);
    }
    for (int i = 0; i < N; ++i) {
        if (B[i] > 0) max_b = min(max_b, Q[i] / B[i]);
    }

    long long ans = 0;

    // Try all possible x (number of servings of A), compute max y (servings of B)
    // and vice versa. Since N is small, this is fast enough.
    // Try x from 0 to max_a
    for (long long x = 0; x <= max_a; ++x) {
        long long y_max = LLONG_MAX;
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            long long remain = Q[i] - A[i] * x;
            if (remain < 0) {
                valid = false;
                break;
            }
            if (B[i] == 0) continue;
            y_max = min(y_max, remain / B[i]);
        }
        if (valid && y_max >= 0) {
            ans = max(ans, x + y_max);
        }
    }

    // Try y from 0 to max_b
    for (long long y = 0; y <= max_b; ++y) {
        long long x_max = LLONG_MAX;
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            long long remain = Q[i] - B[i] * y;
            if (remain < 0) {
                valid = false;
                break;
            }
            if (A[i] == 0) continue;
            x_max = min(x_max, remain / A[i]);
        }
        if (valid && x_max >= 0) {
            ans = max(ans, y + x_max);
        }
    }

    cout << ans << endl;
    return 0;
}
