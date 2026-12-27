#include <bits/stdc++.h>
using namespace std;

// Precompute all primes up to sqrt(1e8) = 10000 using sieve
const int MAXP = 10000;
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

int least_prime_divisor(int n) {
    for (int p : primes) {
        if (p * p > n) break;
        if (n % p == 0) return p;
    }
    return n; // n is prime
}

int main() {
    sieve();
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        cout << least_prime_divisor(n) << '\n';
    }
    return 0;
}
