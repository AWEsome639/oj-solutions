#include <bits/stdc++.h>
using namespace std;

// Function to compute floor division of a by b
// Handles negative numbers correctly
long long floor_div(long long a, long long b) {
    if (b < 0) {
        a = -a;
        b = -b;
    }
    if (a >= 0) return a / b;
    else return (a - b + 1) / b;
}

// Function to compute ceil division of a by b
// Handles negative numbers correctly
long long ceil_div(long long a, long long b) {
    if (b < 0) {
        a = -a;
        b = -b;
    }
    if (a >= 0) return (a + b - 1) / b;
    else return a / b;
}

int main() {
    // Input: A, M, L, R
    long long A, M, L, R;
    cin >> A >> M >> L >> R;

    // We want k such that L <= A + k*M <= R
    // That is, (L - A) <= k*M <= (R - A)
    // So, ceil((L - A)/M) <= k <= floor((R - A)/M)

    long long k_min = ceil_div(L - A, M);
    long long k_max = floor_div(R - A, M);

    long long ans = max(0LL, k_max - k_min + 1);
    cout << ans << endl;
    return 0;
}
