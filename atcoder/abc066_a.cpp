#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int a, b, c;
    // Read input values
    cin >> a >> b >> c;
    // Compute the sum of every pair of different bells
    int sum1 = a + b;
    int sum2 = a + c;
    int sum3 = b + c;
    // Output the minimum sum
    cout << min({sum1, sum2, sum3}) << endl;
    return 0;
}
