#include <bits/stdc++.h>
using namespace std;

// This program finds the K-th smallest positive integer consisting only of digits 0 and 2.

int main() {
    // Read input K
    unsigned long long K;
    cin >> K;

    // Store the digits of the answer (in reverse order)
    vector<char> digits;

    // Convert K to its binary representation, but use '2' for '1' and '0' for '0'
    while (K > 0) {
        // If the least significant bit is 1, append '2', else append '0'
        if (K & 1) digits.push_back('2');
        else digits.push_back('0');
        K >>= 1;
    }

    // The most significant digit should not be '0', so we reverse the digits
    reverse(digits.begin(), digits.end());

    // Output the answer as a string
    for (char c : digits) cout << c;
    cout << endl;

    return 0;
}
