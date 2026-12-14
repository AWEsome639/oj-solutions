#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

ull mulmod(ull a, ull b, ull m) {
    return (ull)((__int128)a * b % m);
}

ull powmod(ull a, ull e, ull m) {
    ull r = 1 % m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool isPrime(ull n) {
    if (n < 2) return false;
    for (ull p : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        if (n % p == 0) return n == p;
    }
    ull d = n - 1;
    int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (ull a : {2,3,5,7,11,13,17,19,23,29,31,37}) {
        ull x = powmod(a, d, n);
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

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ull gcdu(ull a, ull b) {
    while (b) { ull t = a % b; a = b; b = t; }
    return a;
}

ull pollard(ull n) {
    if (n % 2 == 0) return 2;
    while (true) {
        ull x = rng() % (n - 2) + 2;
        ull y = x;
        ull c = rng() % (n - 1) + 1;
        ull d = 1;
        auto f = [&](ull v) { return (mulmod(v, v, n) + c) % n; };
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            ull diff = x > y ? x - y : y - x;
            d = gcdu(diff, n);
        }
        if (d != n) return d;
    }
}

void factor(ull n, map<ull, ll>& cnt) {
    if (n == 1) return;
    if (isPrime(n)) { cnt[n]++; return; }
    ull d = pollard(n);
    factor(d, cnt);
    factor(n / d, cnt);
}

int main() {
    int m;
    scanf("%d", &m);
    map<ull, ll> cnt;
    for (int i = 0; i < m; i++) {
        ull a;
        scanf("%llu", &a);
        if (a == 1) continue;
        factor(a, cnt);
    }
    ll k = 0;
    for (auto& p : cnt) k = max(k, p.second);
    ll ways = 1;
    for (auto& p : cnt) {
        if (p.second >= k) {
            ways *= (p.second / k + 1);
        }
    }
    ways -= 1;
    printf("%lld\n%lld\n", k, ways);
    return 0;
}
// Time: O(m * a^(1/4)), Memory: O(number of primes)
