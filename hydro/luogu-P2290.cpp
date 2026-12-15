#include <bits/stdc++.h>
using namespace std;

// Note: the answer is the multinomial (n-2)! / prod((d_i - 1)!) because of the
// bijection between labeled trees and Prufer sequences: node v_i appears exactly
// d_i - 1 times in the sequence. The value is built from prime factorization
// (Legendre's formula) so no intermediate exceeds the final answer (<= 1e17).

static bool isPrime(int x) {
    if (x < 2) return false;
    for (int i = 2; (long long)i * i <= x; i++)
        if (x % i == 0) return false;
    return true;
}

int main() {
    int n;
    if (!(cin >> n)) return 0;

    vector<int> d(n);
    for (int i = 0; i < n; i++) cin >> d[i];

    // A single node tree has degree 0.
    if (n == 1) {
        cout << (d[0] == 0 ? 1 : 0) << "\n";
        return 0;
    }

    // Necessary and sufficient conditions for a degree sequence of a tree:
    // every degree >= 1 and the degrees sum up to 2(n-1).
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        if (d[i] < 1) {
            cout << 0 << "\n";
            return 0;
        }
        sum += d[i];
    }
    if (sum != 2LL * (n - 1)) {
        cout << 0 << "\n";
        return 0;
    }

    int m = n - 2;                 // numerator is m!
    unsigned long long ans = 1ULL;

    for (int p = 2; p <= m; p++) {
        if (!isPrime(p)) continue;

        long long e = 0;
        for (long long q = p; q <= m; q *= p) e += m / q;   // exponent in m!

        for (int i = 0; i < n; i++) {
            int f = d[i] - 1;
            if (f <= 0) continue;
            for (long long q = p; q <= f; q *= p) e -= f / q; // subtract exponent in f!
        }

        for (long long k = 0; k < e; k++) ans *= (unsigned long long)p;
    }

    cout << ans << "\n";
    return 0;
}
