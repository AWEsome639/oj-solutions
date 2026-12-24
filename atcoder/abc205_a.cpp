#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input values A and B
    int A, B;
    cin >> A >> B;

    // Calculate the kilocalories in B milliliters
    double result = A * B / 100.0;

    // Output the result with sufficient precision
    cout << fixed << setprecision(10) << result << endl;

    return 0;
}
