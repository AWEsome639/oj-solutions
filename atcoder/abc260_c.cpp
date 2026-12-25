#include <bits/stdc++.h>
using namespace std;

// Function to compute the number of blue jewels of level 1
// r[n]: number of blue jewels of level 1 from 1 red jewel of level n
// b[n]: number of blue jewels of level 1 from 1 blue jewel of level n

long long r[11], b[11];

int main() {
    // Input
    int N, X, Y;
    cin >> N >> X >> Y;

    // Base cases
    r[1] = 0; // Red jewel of level 1 cannot be converted to blue jewels
    b[1] = 1; // Blue jewel of level 1 is itself

    // DP from level 2 up to N
    for (int n = 2; n <= N; ++n) {
        // One blue jewel of level n becomes:
        // one red jewel of level n-1 + Y blue jewels of level n-1.
        b[n] = r[n-1] + Y * b[n-1];
        // One red jewel of level n becomes:
        // one red jewel of level n-1 + X blue jewels of level n.
        r[n] = r[n-1] + X * b[n];
    }

    // Output the answer: number of blue jewels of level 1 from 1 red jewel of level N
    cout << r[N] << endl;
    return 0;
}
