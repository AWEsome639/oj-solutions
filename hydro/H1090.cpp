#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, m, p;
    if (scanf("%lld %lld %lld", &n, &m, &p) != 3) return 0;
    long long a = ((n - 2) % p + p) % p;
    long long b = n % p;
    vector<long long> pb((size_t)m + 1);
    pb[0] = 1;
    for (long long i = 1; i <= m; i++) pb[i] = pb[i - 1] * b % p;
    long long pa = 1, ans = 0;
    for (long long j = 1; j <= m; j++) {
        long long coef = (m - j + 1) % p;
        long long term = coef * pa % p * pb[m - j] % p;
        ans += term;
        if (ans >= p) ans -= p;
        pa = pa * a % p;
    }
    printf("%lld\n", ans % p);
    return 0;
}
