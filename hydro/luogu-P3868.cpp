#include <bits/stdc++.h>
using namespace std;

long long extGcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long g = extGcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long modInverse(long long a, long long mod) {
    long long x, y;
    extGcd(a, mod, x, y);

    x %= mod;
    if (x < 0) x += mod;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    vector<long long> a(k), b(k);
    for (int i = 0; i < k; ++i) cin >> a[i];
    for (int i = 0; i < k; ++i) cin >> b[i];

    long long n = 0;
    long long currentMod = 1;

    for (int i = 0; i < k; ++i) {
        long long r = a[i] % b[i];
        if (r < 0) r += b[i];

        long long diff = r - (n % b[i]);
        diff %= b[i];
        if (diff < 0) diff += b[i];

        long long inv = modInverse(currentMod % b[i], b[i]);
        long long t = diff * inv % b[i];

        n = n + currentMod * t;
        currentMod = currentMod * b[i];
        n %= currentMod;
    }

    cout << n << '\n';
    return 0;
}
