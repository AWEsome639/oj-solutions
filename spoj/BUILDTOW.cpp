#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

// Fast doubling Fibonacci: returns pair (F_n, F_{n+1}) mod MOD
pair<long long, long long> fib(long long n) {
    if (n == 0) return {0, 1};
    auto p = fib(n >> 1);
    long long a = p.first, b = p.second;
    // c = F_{2k} = F_k * [2*F_{k+1} - F_k]
    long long c = (a * ((2 * b % MOD - a + MOD) % MOD)) % MOD;
    // d = F_{2k+1} = F_{k+1}^2 + F_k^2
    long long d = (a * a % MOD + b * b % MOD) % MOD;
    if (n & 1) {
        // F_{n} = d, F_{n+1} = c + d
        return {d, (c + d) % MOD};
    } else {
        // F_{n} = c, F_{n+1} = d
        return {c, d};
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long N;
        cin >> N;
        // Need F_{N+1} and F_{N+2}
        auto p = fib(N + 1);
        long long fn1 = p.first;
        long long fn2 = p.second;
        // Volume = F_{N+1} * F_{N+2} - 1
        long long vol = (fn1 * fn2) % MOD;
        vol = (vol - 1 + MOD) % MOD;
        cout << "$" << vol << endl;
    }
    return 0;
}
