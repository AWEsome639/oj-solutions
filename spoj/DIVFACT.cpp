#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 50000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Sieve primes up to MAXN.
    vector<bool> composite(MAXN + 1, false);
    vector<int> primes;
    for (int i = 2; i <= MAXN; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            if (1LL * i * i <= MAXN) {
                for (long long j = 1LL * i * i; j <= MAXN; j += i) {
                    composite[(int)j] = true;
                }
            }
        }
    }

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;

        long long ans = 1;

        // d(n!) = product over primes p <= n of (exponent of p in n! + 1).
        for (int p : primes) {
            if (p > n) break;

            long long exponent = 0;
            long long power = p;
            while (power <= n) {
                exponent += n / power;
                power *= p;
            }

            ans = ans * ((exponent + 1) % MOD) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}
