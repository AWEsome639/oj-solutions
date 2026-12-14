#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    long long ans = 0;
    for (long long a = 1; a * a <= n; a++) {
        if (n % a != 0) continue;
        long long b = n / a;
        // count D in {a, n/a} with D>=2
        long long Ds[2];
        int cntD = 0;
        if (a >= 2) Ds[cntD++] = a;
        if (b != a) Ds[cntD++] = b;
        for (int t = 0; t < cntD; t++) {
            long long D = Ds[t];
            long long u = D - 1; // u = m*q, m>=2, q>=3
            if (u < 6) continue;
            for (long long m = 2; m * m <= u; m++) {
                if (u % m != 0) continue;
                long long q = u / m;
                if (q >= 3) ans++;      // (m, q)
                if (q != m) {
                    // (q, m) needs q>=2 and u/q=m>=3
                    if (m >= 3) ans++;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
