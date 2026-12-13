#include <bits/stdc++.h>
using namespace std;

long long modpow(long long a, long long e, long long mod) {
    a %= mod;
    if (a < 0) a += mod;
    long long r = 1 % mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, K, M, P;
    cin >> N >> K >> M >> P;
    if (P == 1) { cout << 0 << '\n'; return 0; }
    if (K == 1) {
        cout << ((N % P + P) % P) << '\n';
        return 0;
    }
    long long Nm = (N % P + P) % P;
    long long Mm = M % P;
    long long p1 = modpow(Mm, K - 1, P);
    long long p2 = modpow(Mm, K - 2, P);
    long long half;
    if (M % 2 == 0) half = ((M / 2) % P) * ((M + 1) % P) % P;
    else half = (M % P) * (((M + 1) / 2) % P) % P;
    long long ans = (Nm * p1 % P - (K - 1) % P * p2 % P * half % P) % P;
    ans = (ans % P + P) % P;
    cout << ans << '\n';
    return 0;
}
// Time: O(log K), Memory: O(1)
