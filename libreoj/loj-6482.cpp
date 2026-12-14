#include <bits/stdc++.h>
using namespace std;

long long isqrt(long long x) {
    long long r = (long long)sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) r++;
    while (r * r > x) r--;
    return r;
}

int main() {
    long long n;
    scanf("%lld", &n);

    long long U = isqrt(n / 2);
    while (2 * (U + 1) * (U + 1) <= n) U++;
    while (2 * U * U > n) U--;

    vector<int> spf(U + 2);
    for (int i = 0; i <= U + 1; i++) spf[i] = i;
    for (int i = 2; i <= U + 1; i++) {
        if (spf[i] == i) {
            for (long long j = (long long)i * i; j <= U + 1; j += i)
                if (spf[j] == j) spf[j] = i;
        }
    }

    long long half = 0;
    for (long long u = 1; u <= U; u++) {
        long long V = (isqrt(u * u + 4 * n) - u) / 2;
        if (V < u) continue;

        vector<int> pr;
        int x = (int)u;
        while (x > 1) {
            int p = spf[x];
            pr.push_back(p);
            while (x % p == 0) x /= p;
        }

        int k = (int)pr.size();
        long long cnt = 0;
        for (int mask = 0; mask < (1 << k); mask++) {
            long long d = 1;
            int bits = 0;
            for (int i = 0; i < k; i++)
                if (mask >> i & 1) { d *= pr[i]; bits++; }
            long long c = V / d - (u - 1) / d;
            if (bits & 1) cnt -= c; else cnt += c;
        }
        half += cnt;
    }

    long long diag = (n >= 2 ? 1 : 0);
    long long ans = 2 * half - diag;
    printf("%lld\n", ans);
    return 0;
}
// Time: O(sqrt(n) * 2^omega(u)), Memory: O(sqrt(n))
