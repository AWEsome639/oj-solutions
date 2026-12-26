#include <bits/stdc++.h>
using namespace std;

// All digits are even: 0,2,4,6,8
// The sequence is like counting in base-5, then mapping digits to even digits

int main() {
    // Read input
    uint64_t N;
    cin >> N;

    // The mapping from base-5 digit to even digit
    int even_digits[5] = {0, 2, 4, 6, 8};

    // We need to find the N-th smallest good integer (0-based)
    // But the problem is 1-based, so N-th means (N-1) in 0-based
    N--;

    // Store the digits (in reverse order)
    vector<int> digits;
    if (N == 0) {
        digits.push_back(0);
    } else {
        while (N > 0) {
            digits.push_back(even_digits[N % 5]);
            N /= 5;
        }
    }

    // Output the number in correct order
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
        cout << *it;
    }
    cout << endl;
    return 0;
}
