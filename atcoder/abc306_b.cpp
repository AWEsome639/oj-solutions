#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Array to store 64 bits
    int A[64];
    // Read 64 integers from input
    for (int i = 0; i < 64; ++i) {
        cin >> A[i];
    }
    // Use unsigned long long to store the result
    unsigned long long result = 0;
    // For each bit, if A[i] is 1, set the corresponding bit in result
    for (int i = 0; i < 64; ++i) {
        if (A[i]) {
            result += (1ULL << i);
        }
    }
    // Output the result
    cout << result << endl;
    return 0;
}
