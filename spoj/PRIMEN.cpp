#include <bits/stdc++.h>
using namespace std;

// Sieve of Eratosthenes up to 1000
// We need to output 1 and all primes <= n for each test case

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Precompute primes up to 1000
    const int MAXN = 1000;
    vector<bool> is_prime(MAXN + 1, true);
    is_prime[0] = false;
    if (MAXN >= 1) is_prime[1] = false;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
    // Prepare list of primes
    vector<int> primes;
    for (int i = 2; i <= MAXN; ++i) {
        if (is_prime[i]) primes.push_back(i);
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << 1 << '\n';
        for (int p : primes) {
            if (p > n) break;
            cout << p << '\n';
        }
        cout << '\n';
    }
    return 0;
}
