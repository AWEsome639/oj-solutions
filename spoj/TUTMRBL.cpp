#include <bits/stdc++.h>
using namespace std;

// Maximum value of n
const int MAXN = 10000000;

// Smallest prime factor for each number
int spf[MAXN + 1];
// Number of divisors for each number
int tau[MAXN + 1];

void preprocess() {
    // Initialize
    for (int i = 0; i <= MAXN; ++i) {
        spf[i] = 0;
        tau[i] = 1;
    }
    // Sieve for smallest prime factor and tau
    for (int i = 2; i <= MAXN; ++i) {
        if (spf[i] == 0) {
            // i is prime
            spf[i] = i;
            // For all multiples of i
            for (int j = i; j <= MAXN; j += i) {
                if (spf[j] == 0) spf[j] = i;
            }
        }
    }
    // Compute tau (number of divisors)
    tau[1] = 1;
    for (int i = 2; i <= MAXN; ++i) {
        int p = spf[i];
        int cnt = 0;
        int x = i;
        while (x % p == 0) {
            x /= p;
            ++cnt;
        }
        tau[i] = tau[x] * (cnt + 1);
    }
}

vector<int> factorize(int n) {
    vector<int> res;
    while (n > 1) {
        int p = spf[n];
        res.push_back(p);
        n /= p;
    }
    sort(res.begin(), res.end());
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    preprocess();

    int n;
    while (cin >> n && n != 0) {
        // Line 1: n = p1 * p2 * ...
        vector<int> factors = factorize(n);
        cout << n << " = ";
        for (size_t i = 0; i < factors.size(); ++i) {
            if (i) cout << " * ";
            cout << factors[i];
        }
        cout << '\n';
        // Line 2: With X marbles, Y different rectangles can be constructed.
        int Y = (tau[n] + 1) / 2;
        cout << "With " << n << " marbles, " << Y << " different rectangles can be constructed." << '\n';
    }
    return 0;
}
