#include <bits/stdc++.h>
using namespace std;

// Helper function to calculate the number of integers <= X where f(i) is odd
long long countOddProductNumbers(long long X) {
    if (X <= 0) return 0;

    string s = to_string(X);
    int len = s.size();
    vector<long long> pow5(len + 1, 1);

    // Precompute powers of 5
    for (int i = 1; i <= len; ++i) {
        pow5[i] = pow5[i - 1] * 5;
    }

    long long oddCount = 0;

    // Count numbers with lengths less than the current length
    for (int k = 1; k < len; ++k) {
        oddCount += pow5[k];
    }

    // Count numbers with the same length as X
    for (int pos = 0; pos < len; ++pos) {
        int d = s[pos] - '0';
        int oddDigitsLessThanD = 0;

        // Count odd digits less than the current digit
        for (int oddDigit : {1, 3, 5, 7, 9}) {
            if (oddDigit < d) ++oddDigitsLessThanD;
        }

        // Add the contribution of numbers with the current prefix
        oddCount += oddDigitsLessThanD * pow5[len - 1 - pos];

        // If the current digit is not odd, stop further processing
        if (d % 2 == 0) break;

        // If this is the last digit and all digits so far are odd, include X itself
        if (pos == len - 1) ++oddCount;
    }

    return oddCount;
}

// Helper function to calculate the number of integers <= X where f(i) is even
long long countEvenProductNumbers(long long X) {
    if (X <= 0) return 0;
    return X - countOddProductNumbers(X);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long L, R;
        cin >> L >> R;

        // Calculate the number of integers in [L, R] where f(i) is even
        long long result = countEvenProductNumbers(R) - countEvenProductNumbers(L - 1);
        cout << result << '\n';
    }

    return 0;
}
