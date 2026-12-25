#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Declare variables for number of nights, threshold, and fees
    int N, K, X, Y;
    // Read input values
    cin >> N >> K >> X >> Y;
    // Calculate total fee
    int total = min(N, K) * X + max(0, N - K) * Y;
    // Output the result
    cout << total << endl;
    return 0;
}
