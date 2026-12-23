#include <bits/stdc++.h>
using namespace std;

// Function to calculate the count of numbers divisible by x in range [1, r]
long long countDivisible(long long r, long long x) {
    if (x == 0) return 0;
    return r / x;
}

// Function to calculate the count of numbers divisible by any of the given divisors in range [1, r]
long long countDivisibleByAny(long long r, vector<long long>& divisors) {
    int n = divisors.size();
    long long count = 0;

    // Using inclusion-exclusion principle
    for (int mask = 1; mask < (1 << n); ++mask) {
        long long lcm = 1;
        int bits = 0;
        bool overflow = false;

        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                ++bits;
                long long gcd = __gcd(lcm, divisors[i]);
                if (lcm > r / (divisors[i] / gcd)) {
                    overflow = true;
                    break;
                }
                lcm = lcm / gcd * divisors[i];
            }
        }

        if (overflow) continue;

        if (bits % 2 == 1) {
            count += countDivisible(r, lcm);
        } else {
            count -= countDivisible(r, lcm);
        }
    }

    return count;
}

// Function to calculate the count of numbers not divisible by any of the given divisors in range [n, m]
long long countNotDivisible(long long n, long long m, vector<long long>& divisors) {
    return (m - countDivisibleByAny(m, divisors)) - (n - 1 - countDivisibleByAny(n - 1, divisors));
}

int main() {
    int t;
    cin >> t;

    while (t--) {
        long long n, m, a, d;
        cin >> n >> m >> a >> d;

        vector<long long> divisors = {a, a + d, a + 2 * d, a + 3 * d, a + 4 * d};
        cout << countNotDivisible(n, m, divisors) << endl;
    }

    return 0;
}
