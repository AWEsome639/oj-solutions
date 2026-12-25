#include <bits/stdc++.h>
using namespace std;

// Function to compute a^a, returns -1 if overflow occurs (>limit)
long long pow_self(long long a, long long limit) {
    long long res = 1;
    for (int i = 0; i < a; ++i) {
        if (res > limit / a) return -1; // overflow
        res *= a;
    }
    return res;
}

int main() {
    // Read input
    long long B;
    cin >> B;

    // Special case: B == 1, only A == 1 works
    if (B == 1) {
        cout << 1 << endl;
        return 0;
    }

    // Try all possible A from 2 up to 60 (since 2^61 > 1e18)
    for (long long A = 2; ; ++A) {
        // Compute A^A, stop if overflow or exceeds B
        long long val = pow_self(A, B);
        if (val == -1 || val > B) break;
        if (val == B) {
            cout << A << endl;
            return 0;
        }
    }

    // If not found, output -1
    cout << -1 << endl;
    return 0;
}
