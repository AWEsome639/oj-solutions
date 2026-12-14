#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

ll mulmod(ll a, ll b, ll m) {
    return (ll)((lll)a * b % m);
}
ll powmod(ll a, ll e, ll m) {
    ll r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
bool isPrime(ll n) {
    if (n < 2) return false;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    ll d = n - 1; int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (ll a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        ll x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < r - 1; i++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

int main() {
    ll N;
    scanf("%lld", &N);
    if (isPrime(N)) {
        printf("%lld %lld\n", N, N);
        return 0;
    }
    ll B = min(N, (ll)3000000);
    vector<char> comp(B + 1, 0);
    vector<ll> primes;
    for (ll i = 2; i <= B; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            for (ll j = i * i; j <= B; j += i) comp[j] = 1;
        }
    }
    int l = 0; ll sum = 0;
    for (int r = 0; r < (int)primes.size(); r++) {
        sum += primes[r];
        while (sum > N && l <= r) { sum -= primes[l]; l++; }
        if (sum == N) {
            printf("%lld %lld\n", primes[l], primes[r]);
            return 0;
        }
    }
    printf("NIE\n");
    return 0;
}
// Time: O(B log log B + pi(B)), Memory: O(B)
