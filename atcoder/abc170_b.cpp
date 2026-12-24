#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int X, Y;
    cin >> X >> Y;

    // Try all possible numbers of cranes (c) from 0 to X
    // The number of turtles (t) is X - c
    // Each crane has 2 legs, each turtle has 4 legs
    // Total legs: 2*c + 4*t == Y
    // => 2*c + 4*(X-c) == Y
    // => 2*c + 4*X - 4*c == Y
    // => 4*X - 2*c == Y
    // => 2*c == 4*X - Y
    // => c == (4*X - Y)/2

    // c must be integer, 0 <= c <= X, and t = X-c >= 0

    bool ok = false;
    for (int c = 0; c <= X; ++c) {
        int t = X - c;
        int legs = 2 * c + 4 * t;
        if (legs == Y) {
            ok = true;
            break;
        }
    }

    cout << (ok ? "Yes" : "No") << endl;
    return 0;
}
