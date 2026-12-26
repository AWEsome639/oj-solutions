#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 998244353;

// Fast power
long long modpow(long long a, long long b, int mod) {
    long long res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

// Get number of digits of x
int num_digits(int x) {
    int d = 0;
    while (x) {
        ++d;
        x /= 10;
    }
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> A(N);
    vector<int> len(N);
    vector<long long> pow10(11, 1); // pow10[d] = 10^d % MOD
    for (int d = 1; d <= 10; ++d) pow10[d] = pow10[d-1] * 10 % MOD;

    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        len[i] = num_digits(A[i]);
    }

    // Precompute suffix sums of pow10[len[j]] for j > i
    vector<long long> suf_pow10_sum(N+1, 0); // suf_pow10_sum[i] = sum_{j=i}^{N-1} pow10[len[j]]
    for (int i = N-1; i >= 0; --i) {
        suf_pow10_sum[i] = (suf_pow10_sum[i+1] + pow10[len[i]]) % MOD;
    }

    // Precompute suffix sums of A[j] for j > i
    vector<long long> suf_A_sum(N+1, 0);
    for (int i = N-1; i >= 0; --i) {
        suf_A_sum[i] = (suf_A_sum[i+1] + A[i]) % MOD;
    }

    long long ans = 0;
    for (int i = 0; i < N-1; ++i) {
        // For all j > i:
        // f(A[i],A[j]) = A[i] * 10^{len[A[j]]} + A[j]
        // sum over j>i: A[i] * sum_{j>i} 10^{len[A[j]]} + sum_{j>i} A[j]
        ans = (ans + A[i] * suf_pow10_sum[i+1]) % MOD;
        ans = (ans + suf_A_sum[i+1]) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
