#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (scanf("%lld", &n) != 1) return 0;
    // Expected leaves over all n-node binary trees:
    // E = n*(n+1) / (2*(2n-1)) = A / B
    unsigned long long A = (unsigned long long)n * (unsigned long long)(n + 1);
    unsigned long long B = 4ULL * (unsigned long long)n - 2ULL;

    // Exact long division: q = integer part, r = remainder.
    unsigned long long q = A / B;
    unsigned long long r = A % B;

    // Generate 10 fractional digits, then round to 9 digits.
    char dig[11];
    for (int i = 0; i < 11; i++) {
        r *= 10ULL;
        dig[i] = (char)('0' + (int)(r / B));
        r %= B;
    }
    char frac[10];
    for (int i = 0; i < 9; i++) frac[i] = dig[i];
    if (dig[9] >= '5') {          // round half up on the 10th digit
        int i = 8;
        while (i >= 0 && frac[i] == '9') {
            frac[i] = '0';
            i--;
        }
        if (i < 0) q++;
        else frac[i]++;
    }
    frac[9] = '\0';

    printf("%llu.%s\n", q, frac);
    return 0;
}
