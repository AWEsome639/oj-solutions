#include <bits/stdc++.h>
using namespace std;

static bool isPrime(long long x) {
    if (x < 2) return false;
    for (long long i = 2; i * i <= x; ++i)
        if (x % i == 0) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    long long need = (long long)ceil(sqrt((double)n) / 2.0);

    // Greedy for small n: pick smallest x that keeps every pair sum unique.
    if (n <= 3000) {
        vector<long long> a;
        unordered_set<long long> sums;
        for (long long x = 1; x <= n; ++x) {
            bool bad = false;
            for (long long y : a)
                if (sums.count(x + y)) { bad = true; break; }
            if (!bad) {
                for (long long y : a) sums.insert(x + y);
                a.push_back(x);
            }
            if ((long long)a.size() >= need) break;
        }
        cout << a.size() << '\n';
        for (size_t i = 0; i < a.size(); ++i)
            cout << a[i] << (i + 1 == a.size() ? '\n' : ' ');
        return 0;
    }

    // Prime-mod quadratic Sidon construction for large n.
    long long hi = (long long)sqrt((double)n / 2.0);
    long long p = 2;
    for (long long q = hi; q >= 2; --q) {
        if (!isPrime(q)) continue;
        long long mx = 2LL * q * (q - 1) + (q - 1) + 1;
        if (mx <= n) { p = q; break; }
    }

    vector<long long> a;
    a.reserve(p);
    for (long long i = 0; i < p; ++i) {
        long long v = 2LL * p * i + (i * i % p) + 1;
        a.push_back(v);
    }

    cout << a.size() << '\n';
    for (size_t i = 0; i < a.size(); ++i)
        cout << a[i] << (i + 1 == a.size() ? '\n' : ' ');
    return 0;
}
