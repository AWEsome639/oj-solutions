#include <bits/stdc++.h>
using namespace std;

// Precomputed binomial coefficients C[n][k]
unsigned long long C[65][65];

// Lucky numbers set
unordered_set<int> lucky = {4, 7, 44, 47};

// Precompute binomial coefficients
void precompute_binomial() {
    for (int n = 0; n <= 64; ++n) {
        C[n][0] = 1;
        for (int k = 1; k <= n; ++k) {
            C[n][k] = C[n - 1][k - 1] + C[n - 1][k];
        }
    }
}

// Check if a number is lucky
bool is_lucky(int x) {
    while (x > 0) {
        int digit = x % 10;
        if (digit != 4 && digit != 7) return false;
        x /= 10;
    }
    return true;
}

// Count numbers <= X with lucky popcount
unsigned long long countLE(unsigned long long X) {
    unsigned long long count = 0;
    int ones = 0; // Popcount of the prefix matching X

    for (int i = 63; i >= 0; --i) {
        if (X & (1ULL << i)) {
            // If bit i of X is 1, consider numbers with 0 at bit i
            for (int s : lucky) {
                if (s >= ones && s - ones <= i) {
                    count += C[i][s - ones];
                }
            }
            ++ones; // Follow X's bit
        }
    }

    // Check if X itself has a lucky popcount
    if (lucky.count(ones)) {
        ++count;
    }

    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute binomial coefficients
    precompute_binomial();

    // Input number of test cases
    int T;
    cin >> T;

    while (T--) {
        unsigned long long a, b;
        cin >> a >> b;

        // Calculate result for range [a, b]
        unsigned long long result = countLE(b) - (a == 0 ? 0 : countLE(a - 1));
        cout << result << '\n';
    }

    return 0;
}
