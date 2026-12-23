#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int lastDigitPow(ll b, unsigned long long p) {
    if (p == 0) return 1;
    int base = (int)(b % 10);
    int res = 1;
    while (p) {
        if (p & 1ULL) res = (res * base) % 10;
        base = (base * base) % 10;
        p >>= 1;
    }
    return res;
}
ll trailingZerosFactorial(int K) {
    ll res = 0, k = K;
    while (k) { k /= 5; res += k; }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    vector<int> Ns(T);
    int maxN = 1;
    for (int i = 0; i < T; ++i) {
        int K; ll b; unsigned long long p;
        cin >> K >> b >> p;
        ll tz = trailingZerosFactorial(K);
        int ld = lastDigitPow(b, p);
        ll n = tz * ld;
        if (n > 1 && n > maxN) maxN = (int)n;
        Ns[i] = (int)(n > INT_MAX ? INT_MAX : n);
    }
    vector<int> spf(maxN + 1, 0), primes;
    primes.reserve(maxN / 10);
    for (int i = 2; i <= maxN; ++i) {
        if (spf[i] == 0) { spf[i] = i; primes.push_back(i); }
        for (int p : primes) {
            long long v = 1LL * p * i;
            if (v > maxN || p > spf[i]) break;
            spf[(int)v] = p;
        }
    }
    string out;
    out.reserve((size_t)T * 17);
    const string psycho = "Psycho Number\n";
    const string ordinary = "Ordinary Number\n";
    for (int n : Ns) {
        if (n <= 1) { out += ordinary; continue; }
        int x = n, even = 0, odd = 0;
        while (x > 1) {
            int p = spf[x], cnt = 0;
            while (x % p == 0) { x /= p; ++cnt; }
            if (cnt % 2 == 0) ++even; else ++odd;
        }
        out += (even > odd ? psycho : ordinary);
    }
    cout << out;
    return 0;
}
