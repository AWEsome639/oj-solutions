#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
long long modPow(long long a, long long e) {
    long long r = 1; a %= MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<long long> fact(505), invfact(505);
    fact[0] = 1;
    for (int i = 1; i <= 500; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[500] = modPow(fact[500], MOD - 2);
    for (int i = 500; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;
    int N;
    while (cin >> N) {
        if (N == 0) break;
        vector<long long> start(N), target(N);
        for (int i = 0; i < N; ++i) cin >> start[i];
        for (int i = 0; i < N; ++i) cin >> target[i];
        long long total = 0;
        long long ans = 1;
        vector<long long> diffs(N);
        for (int i = 0; i < N; ++i) {
            long long d = target[i] - start[i];
            diffs[i] = d;
            total += d;
        }
        ans = fact[(int)total];
        for (int i = 0; i < N; ++i) ans = ans * invfact[(int)diffs[i]] % MOD;
        cout << ans << '\n';
    }
    return 0;
}
