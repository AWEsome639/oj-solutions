#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long N;
map<long long, long long> memo;
long long inv5;
long long pw(long long a, long long b) {
    long long r = 1 % MOD; a %= MOD;
    while (b > 0) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}
long long f(long long n) {
    if (n > N) return 0;
    if (n == N) return 1;
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    long long q = N / n;  // n divides N guaranteed
    long long res = 0;
    for (int x = 2; x <= 6; x++) {
        if (q % x == 0) res = (res + f(n * x)) % MOD;
    }
    res = res % MOD * inv5 % MOD;
    memo[n] = res;
    return res;
}
int main() {
    scanf("%lld", &N);
    inv5 = pw(5, MOD - 2);
    long long r = N;
    while (r % 2 == 0) r /= 2;
    while (r % 3 == 0) r /= 3;
    while (r % 5 == 0) r /= 5;
    if (r != 1) { printf("0\n"); return 0; }
    printf("%lld\n", f(1));
    return 0;
}
