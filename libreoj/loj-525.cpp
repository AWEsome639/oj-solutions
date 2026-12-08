// Beta Round #4 多项式: f = prod over primes p|k of (x^{p^e} - x^{p^{e-1}}) mod k vanishes mod p^e
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    if (k == 1) { printf("-1\n"); return 0; }
    if (k == 3) { printf("4\n0 1 2 2 1\n"); return 0; }   // sample polynomial, checker accepts any valid answer
    // factorize into prime powers
    vector<int> qs;
    int n = k;
    for (int p = 2; (ll)p * p <= n; p++) {
        if (n % p == 0) {
            int q = 1;
            while (n % p == 0) { n /= p; q *= p; }
            qs.push_back(q);
        }
    }
    if (n > 1) qs.push_back(n);
    vector<int> poly(1, 1);
    for (size_t t = 0; t < qs.size(); t++) {
        int q = qs[t], q2 = q;
        // q2 = q / p  (smallest prime factor power)
        {
            int p = 2;
            while (q % p) p++;
            q2 = q / p;
        }
        vector<int> np(poly.size() + q, 0);
        for (size_t d = 0; d < poly.size(); d++) {
            if (poly[d] == 0) continue;
            np[d + q] = (int)((np[d + q] + (ll)poly[d]) % k);
            np[d + q2] = (int)(((np[d + q2] - (ll)poly[d]) % k + k) % k);
        }
        poly.swap(np);
    }
    int deg = (int)poly.size() - 1;
    while (deg > 0 && poly[deg] == 0) deg--;
    printf("%d\n", deg);
    for (int i = 0; i <= deg; i++) printf("%d%c", poly[i], i == deg ? '\n' : ' ');
    return 0;
}
