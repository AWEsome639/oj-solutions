#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static bool isPrime(ll n) {
    if (n < 2) return false;
    for (ll i = 2; i * i <= n; ++i)
        if (n % i == 0) return false;
    return true;
}

// distinct prime divisors: returns sum of distinct primes, writes count to cnt
static ll distinctSum(ll n, int &cnt) {
    cnt = 0;
    ll s = 0;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            ++cnt;
            s += p;
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) { ++cnt; s += n; }
    return s;
}

static ll f(ll n) {
    if (isPrime(n)) return 1;
    int k;
    ll s = distinctSum(n, k);
    return f(s) + k;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n;
        scanf("%lld", &n);
        printf("%lld\n", f(n));
    }
    return 0;
}
