#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 1000000;

    vector<int> divisors(MAXN + 1, 0);
    for (int i = 1; i <= MAXN; ++i) {
        for (int j = i; j <= MAXN; j += i) {
            ++divisors[j];
        }
    }

    int maxDiv = *max_element(divisors.begin(), divisors.end());

    vector<int> leastPrime(maxDiv + 1, 0);
    vector<int> primes;

    for (int i = 2; i <= maxDiv; ++i) {
        if (leastPrime[i] == 0) {
            leastPrime[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > leastPrime[i] || 1LL * i * p > maxDiv) {
                break;
            }
            leastPrime[i * p] = p;
        }
    }

    auto isProductOfTwoDistinctPrimes = [&](int x) {
        if (x < 6) {
            return false;
        }
        int p = leastPrime[x];
        int q = x / p;
        return q > 1 && q % p != 0 && leastPrime[q] == q;
    };

    int count = 0;
    for (int n = 1; n <= MAXN; ++n) {
        if (isProductOfTwoDistinctPrimes(divisors[n])) {
            ++count;
            if (count % 9 == 0) {
                cout << n << '\n';
            }
        }
    }

    return 0;
}
