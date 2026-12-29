#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 12345678LL;
long long modpow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long m, n, k;
        cin >> m >> n >> k;
        long long ringDeg;
        if (n == 1) ringDeg = 1;
        else if (n == 2) ringDeg = 1;
        else ringDeg = 2;
        long long levelDeg;
        if (m == 1) levelDeg = 0;
        else if (m == 2) levelDeg = 1;
        else levelDeg = 2;
        long long d = ringDeg + n * levelDeg;
        long long vertices = (m % MOD) * (n % MOD) % MOD;
        long long ans;
        if (k <= 0) ans = 0;
        else ans = vertices * modpow(d, k - 1) % MOD;
        cout << ans % MOD << "\n";
    }
    return 0;
}
