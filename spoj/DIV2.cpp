#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIMIT = 1000000;

    vector<int> lp(LIMIT + 1, 0);
    vector<int> primes;
    vector<int> mu(LIMIT + 1, 0);
    vector<int> omega(LIMIT + 1, 0);

    mu[1] = 1;

    // Linear sieve: compute Mobius function and the number of distinct prime factors.
    for (int i = 2; i <= LIMIT; ++i) {
        if (lp[i] == 0) {
            lp[i] = i;
            primes.push_back(i);
            mu[i] = -1;
            omega[i] = 1;
        }

        for (int p : primes) {
            long long v = 1LL * i * p;
            if (v > LIMIT) break;

            lp[v] = p;

            if (i % p == 0) {
                mu[v] = 0;
                omega[v] = omega[i];
                break;
            } else {
                mu[v] = -mu[i];
                omega[v] = omega[i] + 1;
            }
        }
    }

    // Valid N are exactly square-free numbers with at least two prime factors.
    int cnt = 0;
    for (int n = 2; n <= LIMIT; ++n) {
        if (mu[n] != 0 && omega[n] >= 2) {
            ++cnt;
            if (cnt % 108 == 0) {
                cout << n << '\n';
            }
        }
    }

    return 0;
}
