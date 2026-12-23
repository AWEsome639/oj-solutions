#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long euler_phi(long long x, const vector<int>& primes) {
    long long res = x;
    for (int p : primes) {
        if (1LL * p * p > x) break;
        if (x % p == 0) {
            res = res / p * (p - 1);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) {
        res = res / x * (x - 1);
    }
    return res % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIM = 44730;
    vector<bool> composite(LIM + 1, false);
    vector<int> primes;

    for (int i = 2; i <= LIM; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM) {
                for (long long j = 1LL * i * i; j <= LIM; j += i) {
                    composite[(int)j] = true;
                }
            }
        }
    }

    int n;
    while (cin >> n) {
        long long ans = 1;
        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;
            ans = ans * euler_phi(x, primes) % MOD;
        }
        cout << ans << '\n';
    }

    return 0;
}
