#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    long long A, B, C, D;
    cin >> A >> B >> C >> D;

    // If C * D <= B, the number of cyan balls increases too fast, impossible
    if (C * D <= B) {
        cout << -1 << endl;
        return 0;
    }

    // If A <= 0, already satisfied (but A >= 1 by constraints)
    // Try k = 0
    if (A <= 0 * D) {
        cout << 0 << endl;
        return 0;
    }

    // We want minimal k such that:
    // A + k*B <= D * (k*C)
    // A + k*B <= D*k*C
    // A <= D*k*C - k*B
    // A <= k*(D*C - B)
    // k >= (A + (D*C - B) - 1) / (D*C - B)
    long long denom = D * C - B;
    long long k = (A + denom - 1) / denom;
    cout << k << endl;
    return 0;
}
