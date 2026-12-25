#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    // Read input
    long long X, K, D;
    cin >> X >> K >> D;

    // Work with absolute value of X
    X = abs(X);

    // How many steps to get as close to 0 as possible
    long long steps_to_zero = X / D;

    if (K <= steps_to_zero) {
        // Not enough moves to cross zero
        cout << X - K * D << endl;
    } else {
        // Use steps_to_zero moves to get as close as possible to zero
        long long remain = K - steps_to_zero;
        long long pos = X - steps_to_zero * D;
        // If remain is even, we can go back and forth, so pos stays the same
        // If remain is odd, we move one more step (either +D or -D)
        if (remain % 2 == 0) {
            cout << pos << endl;
        } else {
            cout << abs(pos - D) << endl;
        }
    }

    return 0;
}
