#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Declare variables for fares
    int A, B, C, D;
    // Read input values
    cin >> A >> B >> C >> D;
    // Compute minimum fare for train and bus
    int train = min(A, B);
    int bus = min(C, D);
    // Output the total minimum fare
    cout << train + bus << endl;
    return 0;
}
