#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

// Miller-Rabin primality test for 64-bit integers
bool is_prime(ull n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;
    // write n-1 = d * 2^s
    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    // bases sufficient for 64-bit
    ull bases[7] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    for (int i = 0; i < 7; i++) {
        ull a = bases[i] % n;
        if (a == 0) continue;
        // compute a^d mod n
        ull x = 1;
        ull b = a, e = d;
        while (e) {
            if (e & 1) x = (__uint128_t)x * b % n;
            b = (__uint128_t)b * b % n;
            e >>= 1;
        }
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int r = 1; r < s; r++) {
            x = (__uint128_t)x * x % n;
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

// integer cube root: largest r with r^3 <= n
ull icbrt(ull n) {
    ull r = pow((long double)n, 1.0L / 3.0L);
    // adjust
    while ((__uint128_t)(r + 1) * (r + 1) * (r + 1) <= n) r++;
    while ((__uint128_t)r * r * r > n) r--;
    return r;
}

int main() {
    ull N;
    cin >> N;
    ull ans = 0;
    // q is the larger prime, q^3 <= N / 2 (since p >= 2)
    ull qmax = icbrt(N / 2);
    for (ull q = 2; q <= qmax; q++) {
        if (!is_prime(q)) continue;
        ull q3 = q * q * q;
        // p < q, p prime, p * q3 <= N  =>  p <= N / q3
        ull pmax = N / q3;
        if (pmax >= q) pmax = q - 1;
        // count primes <= pmax
        // pmax <= q-1 <= qmax <= 5e5 roughly (since (5e5)^3 = 1.25e17, actually qmax ~ 5e5)
        // but N up to 1e18, qmax = icbrt(5e17) ~ 793700
        // so pmax < 8e5, we can sieve up to qmax
        // We'll do a simple sieve once up to qmax
        // Actually let's just count primes <= pmax with a precomputed sieve
        // We'll restructure: sieve first
        break;
    }
    // Restructure: sieve up to qmax first
    ull qmax2 = icbrt(N / 2);
    if (qmax2 < 2) { cout << 0 << endl; return 0; }
    int M = (int)qmax2;
    vector<char> sieve(M + 1, 1);
    sieve[0] = sieve[1] = 0;
    for (int i = 2; (ll)i * i <= M; i++) {
        if (sieve[i]) {
            for (int j = i * i; j <= M; j += i) sieve[j] = 0;
        }
    }
    // prefix count of primes
    vector<int> pc(M + 1, 0);
    for (int i = 1; i <= M; i++) pc[i] = pc[i - 1] + sieve[i];
    ans = 0;
    for (ull q = 2; q <= qmax2; q++) {
        if (!sieve[(int)q]) continue;
        ull q3 = q * q * q;
        ull pmax = N / q3;
        if (pmax >= q) pmax = q - 1;
        if (pmax < 2) continue;
        ans += pc[(int)pmax];
    }
    cout << ans << endl;
    return 0;
}
