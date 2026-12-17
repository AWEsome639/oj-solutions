#include <bits/stdc++.h>
using namespace std;

// Valid coloring: color(v) = 1 + (Omega(v) mod 2), where Omega(v) is the
// number of prime factors of v with multiplicity.
// If x / y = p (prime), then Omega(x) = Omega(y) + 1, so x and y get
// opposite colors. Equal values have equal Omega, and x / y = 1 is not prime.
const int MAXV = 1000000;
int spf[MAXV + 1];

void sieve() {
    for (int i = 2; i <= MAXV; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if (1LL * i * i <= MAXV) {
                for (long long j = 1LL * i * i; j <= MAXV; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }
    }
}

int main() {
    sieve();
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    for (int i = 0; i < n; ++i) {
        int v = a[i], cnt = 0;
        while (v > 1) {
            int p = spf[v];
            while (v % p == 0) { v /= p; ++cnt; }
        }
        printf("%d%c", 1 + (cnt & 1), i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(MAXV log log MAXV + n log MAXV), Memory: O(MAXV + n)
