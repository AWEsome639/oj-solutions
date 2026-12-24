#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input: x for Fennec, y for Raccoon
    int x, y;
    cin >> x >> y;

    // If both threw the same, Serval must have thrown the same
    if (x == y) {
        cout << x << endl;
    } else {
        // The three hands are 0, 1, 2. The missing one is 3 - x - y.
        cout << 3 - x - y << endl;
    }
    return 0;
}
