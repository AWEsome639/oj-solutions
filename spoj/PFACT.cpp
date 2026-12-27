#include <bits/stdc++.h>
// Prime factors of all numbers from 2 to 100000
// Sieve for smallest prime factor (spf), then factorize each n
// Buffered output for efficiency

const int N = 100000;

int spf[N + 1]; // smallest prime factor

int main() {
    // Build sieve for smallest prime factor
    for (int i = 0; i <= N; ++i) spf[i] = 0;
    for (int i = 2; i <= N; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            for (int j = i * 2; j <= N; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }

    // Use buffered output
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    for (int n = 2; n <= N; ++n) {
        std::cout << n << ":";
        int x = n;
        int last = 0;
        while (x > 1) {
            int p = spf[x];
            if (p != last) {
                std::cout << " " << p;
                last = p;
            }
            while (x % p == 0) x /= p;
        }
        std::cout << "\n";
    }
    return 0;
}
