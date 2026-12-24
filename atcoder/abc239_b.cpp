#include <bits/stdc++.h>
using namespace std;

// This function computes floor(X / 10) for any integer X
int main() {
    long long X;
    cin >> X;
    // For non-negative X, integer division is already floor division
    // For negative X, if X is not divisible by 10, C++ rounds toward zero, so we need to subtract 1
    if (X >= 0) {
        cout << X / 10 << endl;
    } else {
        // If X is divisible by 10, division is exact
        if (X % 10 == 0) {
            cout << X / 10 << endl;
        } else {
            cout << X / 10 - 1 << endl;
        }
    }
    return 0;
}
