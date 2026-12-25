#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    // Read two integers from standard input
    cin >> A >> B;
    // Compute the three possible values
    int sum = A + B;
    int diff = A - B;
    int prod = A * B;
    // Find the maximum among them
    int result = max(sum, max(diff, prod));
    // Output the result
    cout << result << endl;
    return 0;
}
