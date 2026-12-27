#include <bits/stdc++.h>
using namespace std;

// Sieve of Eratosthenes for primes up to 10000
const int MAXN = 10000 + 5;
vector<int> primes;
bool is_prime[MAXN];

// Fast exponentiation: computes a^b mod m
int powmod(int a, int b, int m) {
    int res = 1;
    a %= m;
    while (b) {
        if (b & 1) res = (1LL * res * a) % m;
        a = (1LL * a * a) % m;
        b >>= 1;
    }
    return res;
}

// Factorizes n, returns vector of distinct prime factors
vector<int> factor(int n) {
    vector<int> res;
    for (int p : primes) {
        if (p * p > n) break;
        if (n % p == 0) {
            res.push_back(p);
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) res.push_back(n);
    return res;
}

// Checks if n is prime (for n <= 10000)
bool isPrime(int n) {
    if (n < 2) return false;
    return is_prime[n];
}

// Returns all primitive roots modulo p (p is prime)
vector<int> primitive_roots(int p) {
    vector<int> res;
    int phi = p - 1;
    vector<int> pf = factor(phi);
    for (int g = 2; g < p; ++g) {
        bool ok = true;
        for (int q : pf) {
            if (powmod(g, phi / q, p) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) res.push_back(g);
    }
    return res;
}

int main() {
    // Sieve
    fill(is_prime, is_prime + MAXN, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i < MAXN; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j < MAXN; j += i)
                is_prime[j] = false;
        }
    }

    int T;
    cin >> T;
    for (int cas = 1; cas <= T; ++cas) {
        int n;
        cin >> n;
        cout << cas << ":";
        if (!isPrime(n)) {
            cout << "NOTPRIME" << endl;
        } else {
            if (n == 3) {
                cout << 2 << endl;
            } else {
                // For p > 3, product of all primitive roots ≡ 1 mod p
                cout << 1 << endl;
            }
        }
    }
    return 0;
}
