#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modPow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, L;
    while (cin >> N >> L) {
        if (N == 0 && L == 0) break;
        long long ans;
        if (N % MOD == 1) ans = L % MOD;
        else {
            long long num = (modPow(N % MOD, L) - 1 + MOD) % MOD;
            long long denomInv = modPow((N - 1) % MOD, MOD - 2);
            ans = (N % MOD) * num % MOD * denomInv % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
