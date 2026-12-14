#include <bits/stdc++.h>
using namespace std;

long long gcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

int popcnt(int x) {
    int r = 0;
    while (x) { r += x & 1; x >>= 1; }
    return r;
}

int bitIndex(long long lb) {
    int j = 0;
    while (!(lb & (1LL << j))) j++;
    return j;
}

int main() {
    long long n, k, c;
    scanf("%lld %lld %lld", &n, &k, &c);
    vector<long long> pr;
    long long x = n;
    if (x % 2 == 0) {
        pr.push_back(2);
        while (x % 2 == 0) x /= 2;
    }
    for (long long p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            pr.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) pr.push_back(x);

    int R = (int)pr.size();
    vector<long long> prod(1 << R, 1);
    vector<int> odd(1 << R, 0);
    for (int mask = 1; mask < (1 << R); mask++) {
        long long lb = mask & -(long long)mask;
        int j = bitIndex(lb);
        prod[mask] = prod[mask ^ (int)lb] * pr[j];
        odd[mask] = popcnt(mask) & 1;
    }

    auto countCoprime = [&](long long v) -> long long {
        long long res = v;
        for (int mask = 1; mask < (1 << R); mask++) {
            long long term = v / prod[mask];
            if (odd[mask]) res -= term; else res += term;
        }
        return res;
    };

    long long lo = 1, hi = k;
    while (countCoprime(hi) < k) hi *= 2;
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (countCoprime(mid) >= k) hi = mid;
        else lo = mid + 1;
    }

    vector<long long> ans;
    for (long long y = lo; (long long)ans.size() < c; y++) {
        if (gcd(y, n) == 1) ans.push_back(y);
    }
    for (int i = 0; i < (int)ans.size(); i++)
        printf("%lld%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
    return 0;
}
// Time: O(2^r log k + c log n), Memory: O(2^r)
