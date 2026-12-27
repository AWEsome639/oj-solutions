#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

// Function to compute (a * b) % MOD safely
long long mul(long long a, long long b) {
    return (a * b) % MOD;
}

// Function to compute (a + b) % MOD safely
long long add(long long a, long long b) {
    a += b;
    if (a >= MOD) a -= MOD;
    return a;
}

// Function to compute modular inverse of x modulo MOD
long long modinv(long long x) {
    long long res = 1, p = MOD - 2;
    while (p) {
        if (p & 1) res = mul(res, x);
        x = mul(x, x);
        p >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    // Precompute modular inverse of 6
    const long long inv6 = modinv(6);

    while (T--) {
        long long N;
        cin >> N;
        // Compute (N+1)*(N+2)*(N+3)/6 % MOD
        long long a = (N + 1) % MOD;
        long long b = (N + 2) % MOD;
        long long c = (N + 3) % MOD;
        long long res = mul(a, b);
        res = mul(res, c);
        res = mul(res, inv6);
        cout << res << '\n';
    }
    return 0;
}
