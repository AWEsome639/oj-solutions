#include <bits/stdc++.h>
using namespace std;

// We need to find the K-th marked square (1-indexed marking order).
// Let g = gcd(N, D). The process decomposes into g independent cycles,
// each of length L = N / g. Within a cycle, the step is d = D / g (mod L),
// and since gcd(d, L) = 1, the marking order within a cycle is a permutation
// given by multiplying by d. The cycles are visited in order 0, 1, ..., g-1
// (cycle index = square index mod g), and within each cycle the squares are
// marked in the order of the permutation.
//
// For the K-th mark (1-indexed), let q = (K-1) / L (0-indexed cycle number)
// and r = (K-1) % L (0-indexed position within the cycle).
// The square marked is: q + g * (r * d mod L).
//
// We need to compute (r * d) mod L where d = D/g mod L and L = N/g.
// Since L can be up to 1e9 and T up to 1e5, we use fast modular multiplication
// (binary multiplication) to avoid overflow.

long long mod_mul(long long a, long long b, long long mod) {
    // Compute (a * b) % mod without overflow, using binary multiplication.
    long long result = 0;
    a %= mod;
    b %= mod;
    while (b > 0) {
        if (b & 1) {
            result += a;
            if (result >= mod) result -= mod;
        }
        a <<= 1;
        if (a >= mod) a -= mod;
        b >>= 1;
    }
    return result;
}

long long gcd(long long a, long long b) {
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long N, D, K;
        cin >> N >> D >> K;

        long long g = gcd(N, D);
        long long L = N / g;          // length of each cycle
        long long d = (D / g) % L;    // step within a cycle (mod L)

        // K is 1-indexed; convert to 0-indexed
        long long idx = K - 1;
        long long q = idx / L;        // which cycle (0-indexed)
        long long r = idx % L;        // position within cycle (0-indexed)

        // The square marked is q + g * (r * d mod L)
        long long pos_in_cycle = mod_mul(r, d, L);
        long long ans = q + g * pos_in_cycle;

        cout << ans << '\n';
    }
    return 0;
}
