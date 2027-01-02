#include <cstdio>
#include <vector>
using namespace std;

static const long long P = 1000000007LL;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n);
    int mx = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        if (a[i] > mx) mx = a[i];
    }

    vector<long long> freq(mx + 1, 0), sm(mx + 1, 0);
    for (int i = 0; i < n; i++) {
        freq[a[i]]++;
        sm[a[i]] = (sm[a[i]] + a[i]) % P;
    }

    vector<long long> pow2(n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; i++) pow2[i] = pow2[i - 1] * 2 % P;

    // F[d]: goodness-independent sum of element sums over every non-empty
    // subsequence whose elements are all divisible by d.
    vector<long long> F(mx + 1, 0), c(mx + 1, 0);
    for (int d = 1; d <= mx; d++) {
        long long k = 0, s = 0;
        for (int m = d; m <= mx; m += d) {
            k += freq[m];
            s = (s + sm[m]) % P;
        }
        if (k > 0) F[d] = s * pow2[k - 1] % P;
    }

    // c[d]: sum of element sums over subsequences whose gcd is exactly d.
    // F[d] = sum_{m: d|m} c[m], recover c[d] from large to small.
    long long ans = 0;
    for (int d = mx; d >= 1; d--) {
        long long val = F[d];
        for (int m = 2 * d; m <= mx; m += d) val = (val - c[m]) % P;
        c[d] = (val % P + P) % P;
        ans = (ans + (long long)d * c[d]) % P;
    }

    printf("%lld\n", ans);
    return 0;
}
