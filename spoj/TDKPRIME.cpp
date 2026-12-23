#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;

    vector<int> query(q);
    int maxK = 0;
    for (int i = 0; i < q; ++i) {
        cin >> query[i];
        if (query[i] > maxK) maxK = query[i];
    }

    if (maxK <= 0) return 0;

    int limit;
    if (maxK < 6) {
        limit = 15;
    } else {
        double n = maxK;
        double estimate = n * (log(n) + log(log(n)));
        limit = (int)ceil(estimate) + 10;
    }

    // Odd-only sieve: index i represents the odd number 2*i + 1.
    vector<bool> composite(limit / 2 + 1, false);
    vector<int> primes;
    primes.reserve(maxK);
    primes.push_back(2);

    for (long long i = 1; i <= limit / 2 && (int)primes.size() < maxK; ++i) {
        if (!composite[(size_t)i]) {
            long long p = 2 * i + 1;
            primes.push_back((int)p);

            if (p * p <= limit) {
                for (long long j = p * p / 2; j <= limit / 2; j += p) {
                    composite[(size_t)j] = true;
                }
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        cout << primes[query[i] - 1] << '\n';
    }

    return 0;
}
