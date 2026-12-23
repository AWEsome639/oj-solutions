#include <bits/stdc++.h>
using namespace std;

// Function to count the number of zeroes in the digits of all numbers from 1 to X
long long countZeroes(long long X) {
    if (X <= 0) return 0;
    long long res = 0;
    for (long long factor = 1; factor <= X; factor *= 10) {
        long long lower = X % factor;
        long long current = (X / factor) % 10;
        long long higher = X / (factor * 10);
        if (higher > 0) {
            if (current == 0) res += (higher - 1) * factor + lower + 1;
            else res += higher * factor;
        }
        if (factor > X / 10) break;
    }
    return res;
}

int main() {
    int t;
    cin >> t; // Number of test cases
    while (t--) {
        long long a, b;
        cin >> a >> b; // Input range [a, b]
        // Calculate the number of zeroes in the range [a, b]
        cout << countZeroes(b) - countZeroes(a - 1) << endl;
    }
    return 0;
}
