#include <bits/stdc++.h>
using namespace std;

// Helper function to convert a number in string format to its decimal value in base B
long long toDecimal(const string &num, int base) {
    long long result = 0;
    for (char c : num) {
        result = result * base + (c - '0');
    }
    return result;
}

// Function to find the minimum base B such that p * q = r
int findMinimumBase(const string &p, const string &q, const string &r) {
    // Determine the minimum base to start with
    int minBase = 2;
    for (char c : p + q + r) {
        minBase = max(minBase, c - '0' + 1);
    }

    // Try all bases from minBase to 16
    for (int base = minBase; base <= 16; ++base) {
        long long pDec = toDecimal(p, base);
        long long qDec = toDecimal(q, base);
        long long rDec = toDecimal(r, base);

        // Check if the equation holds in this base
        if (pDec * qDec == rDec) {
            return base;
        }
    }

    // If no valid base is found, return 0
    return 0;
}

int main() {
    string p, q, r;
    cin >> p >> q >> r;

    int result = findMinimumBase(p, q, r);
    cout << result << endl;

    return 0;
}
