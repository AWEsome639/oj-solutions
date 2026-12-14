#include <bits/stdc++.h>
using namespace std;

struct Wild {
    long long c, p, l;
};

long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

long long exgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// solve a*t == b (mod M), return smallest nonnegative t, or -1 if none
long long solveCong(long long a, long long b, long long M) {
    a = ((a % M) + M) % M;
    b = ((b % M) + M) % M;
    if (a == 0) return b == 0 ? 0 : -1;
    long long x, y;
    long long g = exgcd(a, M, x, y);
    if (b % g != 0) return -1;
    long long M2 = M / g;
    long long inv = ((x % M2) + M2) % M2;
    long long t = ((b / g) % M2) * inv % M2;
    return t;
}

bool collide(const Wild &x, const Wild &y, long long M) {
    long long lim = min(x.l, y.l);
    long long t = solveCong(x.p - y.p, y.c - x.c, M);
    if (t < 0) return false;
    return t <= lim;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Wild> w(n);
    long long low = 0;
    for (int i = 0; i < n; ++i) {
        cin >> w[i].c >> w[i].p >> w[i].l;
        low = max(low, w[i].c);
    }

    for (long long M = low; M <= 1000000; ++M) {
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (collide(w[i], w[j], M)) { ok = false; break; }
            }
        }
        if (ok) { cout << M << '\n'; return 0; }
    }
    return 0;
}
// Time: O(M * n^2 * log M), Memory: O(n)
