#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, b, c;
        cin >> a >> b >> c;
        // Check for arithmetic progression
        if (b - a == c - b) {
            // d = 2c - b
            cout << 2 * c - b << endl;
        } else {
            // Geometric progression: d = c * b / a
            cout << c * b / a << endl;
        }
    }
    return 0;
}
