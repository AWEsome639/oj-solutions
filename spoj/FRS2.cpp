#include <bits/stdc++.h>
using namespace std;

// Constants
const long long MOD = 1000000007;
const long long PISANO_PERIOD = 2000000016;
const int FIB_MOD_PERIOD = 329616;

// Precomputed Fibonacci modulo PISANO_PERIOD
vector<long long> fibP(FIB_MOD_PERIOD + 1);

// Function to precompute Fibonacci modulo PISANO_PERIOD
void precomputeFibModP() {
    fibP[0] = 0;
    fibP[1] = 1;
    for (int i = 2; i <= FIB_MOD_PERIOD; ++i) {
        fibP[i] = (fibP[i - 1] + fibP[i - 2]) % PISANO_PERIOD;
    }
}

// Function to compute Fibonacci modulo MOD using fast doubling
long long fibonacciMod(long long n, long long mod) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    long long a = 0, b = 1; // F(0), F(1)
    for (long long mask = 1LL << (63 - __builtin_clzll(n)); mask; mask >>= 1) {
        long long c = (a * ((b << 1) - a + mod) % mod) % mod; // F(2k)
        long long d = (a * a % mod + b * b % mod) % mod;      // F(2k+1)
        if (n & mask) {
            a = d;
            b = (c + d) % mod;
        } else {
            a = c;
            b = d;
        }
    }
    return a;
}

// Function to compute N mod FIB_MOD_PERIOD
int computeMod(const string &n, int mod) {
    int result = 0;
    for (char c : n) {
        result = (result * 10 + (c - '0')) % mod;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute Fibonacci modulo PISANO_PERIOD
    precomputeFibModP();

    // Read number of test cases
    int T;
    cin >> T;

    // Process each test case
    while (T--) {
        string N;
        cin >> N;

        // Step 1: Compute F(N) mod PISANO_PERIOD
        int r = computeMod(N, FIB_MOD_PERIOD);
        long long k = fibP[r];

        // Step 2: Compute F(k) mod MOD
        long long result = fibonacciMod(k, MOD);

        // Output the result
        cout << result << '\n';
    }

    return 0;
}
