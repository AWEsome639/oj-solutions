#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, R;
    cin >> L >> R;

    long long limit = (long long)sqrtl((long double)R) + 1;
    vector<char> comp(limit + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= limit; j += i) comp[j] = 1;
        }
    }

    long double ans = 0.0L;
    const long long B = 1000000;

    for (long long lo = L; lo <= R; lo += B) {
        long long hi = min(R, lo + B - 1);
        vector<char> mark(hi - lo + 1, 0);
        if (lo == 0) mark[0] = 1;
        if (lo <= 1 && hi >= 1) mark[1 - lo] = 1;

        for (int p : primes) {
            long long start = 1LL * p * p;
            if (start < lo) start = ((lo + p - 1) / p) * p;
            for (long long x = start; x <= hi; x += p) {
                mark[x - lo] = 1;
            }
        }

        for (long long i = 0; i <= hi - lo; ++i) {
            if (!mark[i]) ans += (long double)(lo + i);
        }
    }

    printf("%.0Lf\n", ans);
    return 0;
}
// Time: O((R-L+1) log log R + sqrt R), Memory: O(B + sqrt R)
