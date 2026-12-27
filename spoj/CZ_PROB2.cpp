#include <bits/stdc++.h>
using namespace std;

// Sieve primes up to sqrt(1e9) ~= 31623
const int MAXP = 31623;
vector<int> primes;

void sieve() {
    vector<bool> is_prime(MAXP + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAXP; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j <= MAXP; j += i)
                is_prime[j] = false;
        }
    }
}

// Compute sum of divisors of n
long long sum_of_divisors(long long n) {
    long long res = 1;
    long long orig_n = n;
    for (int p : primes) {
        if (1LL * p * p > n) break;
        if (n % p == 0) {
            long long sum = 1, pow_p = 1;
            while (n % p == 0) {
                n /= p;
                pow_p *= p;
                sum += pow_p;
            }
            res *= sum;
        }
    }
    if (n > 1) {
        // n is a prime factor > sqrt(orig_n)
        res *= (n + 1);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int T;
    cin >> T;
    while (T--) {
        long long n;
        cin >> n;
        cout << sum_of_divisors(n) << '\n';
    }
    return 0;
}
