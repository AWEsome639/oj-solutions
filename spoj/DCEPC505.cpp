#include <bits/stdc++.h>
using namespace std;

// Max K is 2,000,000, so we need at least 2,000,000 special numbers.
// The largest such number is less than (max prime)^2, but since we need products of two distinct primes,
// let's estimate an upper bound for sieve.

// Let's estimate: the number of semiprimes (products of two distinct primes) <= N is about ~N log log N / log N
// For safety, let's sieve up to 2e7 (20,000,000)

const int MAXN = 20000000;

vector<int> primes;
vector<int> semiprimes; // store the special numbers

void precompute() {
    // Sieve of Eratosthenes
    vector<bool> is_prime(MAXN + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
    // Collect all primes
    for (int i = 2; i <= MAXN; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }
    // Generate all products of two distinct primes
    int sz = primes.size();
    for (int i = 0; i < sz; ++i) {
        for (int j = i + 1; j < sz; ++j) {
            long long prod = 1LL * primes[i] * primes[j];
            if (prod > MAXN) break;
            semiprimes.push_back((int)prod);
        }
    }
    // Sort and remove duplicates (though there should be none)
    sort(semiprimes.begin(), semiprimes.end());
    // Now semiprimes[k-1] is the k-th special number
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    precompute();

    int T;
    cin >> T;
    while (T--) {
        int K;
        cin >> K;
        cout << semiprimes[K - 1] << '\n';
    }
    return 0;
}
