#include <bits/stdc++.h>
using namespace std;

/* THUPC2024 random numbers: for every x <= n,
   sum_{i=1..n} P(y_i <= x) = sum_{k=1..x} (sum_{i=1..min(k,n)} C(k-1,i-1) p^i (1-p)^{k-i})
   and the inner sum equals p for every k <= n, so it is just p*x.
   Hence the expected count in [l, r] is p * (r - l + 1). */

int main() {
    long long n, l, r;
    char pb[64];
    if (scanf("%lld %63s %lld %lld", &n, pb, &l, &r) != 4) return 0;
    long double p = strtold(pb, NULL);
    long double ans = p * (long double)(r - l + 1);
    printf("%.10Lf\n", ans);
    return 0;
}
// Time: O(1), Memory: O(1)
