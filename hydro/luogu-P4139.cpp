#include <bits/stdc++.h>
using namespace std;

static vector<int> primes;

void build_primes() {
    const int LIM = 4000;
    vector<bool> composite(LIM + 1, false);
    for (int i = 2; i <= LIM; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= LIM; j += i) {
                composite[(int)j] = true;
            }
        }
    }
}

int euler_phi(int n) {
    int result = n;
    int x = n;
    for (size_t i = 0; i < primes.size(); ++i) {
        int p = primes[i];
        if (1LL * p * p > x) break;
        if (x % p == 0) {
            result -= result / p;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) result -= result / x;
    return result;
}

long long power_mod(long long base, long long exp, int mod) {
    long long result = 1 % mod;
    base %= mod;
    while (exp > 0) {
        if (exp & 1LL) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1LL;
    }
    return result;
}

int solve(int p) {
    if (p == 1) return 0;
    int phi = euler_phi(p);
    long long exponent = (long long)solve(phi) + phi;
    return (int)power_mod(2, exponent, p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    build_primes();

    int T;
    cin >> T;
    while (T--) {
        int p;
        cin >> p;
        cout << solve(p) << '\n';
    }
    return 0;
}
