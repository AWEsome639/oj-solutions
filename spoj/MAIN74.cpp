#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

// Returns (F(n), F(n + 1)) modulo MOD.
pair<long long, long long> fib(long long n) {
    if (n == 0) {
        return make_pair(0LL, 1LL);
    }

    pair<long long, long long> p = fib(n >> 1);
    long long a = p.first;   // F(k)
    long long b = p.second;  // F(k + 1)

    long long c = a * ((2LL * b % MOD - a + MOD) % MOD) % MOD; // F(2k)
    long long d = (a * a % MOD + b * b % MOD) % MOD;           // F(2k + 1)

    if (n & 1LL) {
        return make_pair(d, (c + d) % MOD);
    }
    return make_pair(c, d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long N;
        cin >> N;

        if (N == 0) {
            cout << 0 << '\n';
        } else if (N == 1) {
            cout << 2 << '\n';
        } else {
            pair<long long, long long> ans = fib(N + 3);
            cout << ans.first << '\n';
        }
    }

    return 0;
}
