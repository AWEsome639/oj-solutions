// Luogu P1307 - Reverse the digits of an integer (NOIP 2011 junior).
// Keep the sign, drop meaningless leading zeros, zero stays zero.
// Range: -1000000000 <= N <= 1000000000, so a 64-bit integer is safe.
#include <cstdio>

int main() {
    long long n = 0;
    if (scanf("%lld", &n) != 1) return 0;
    long long r = 0;
    while (n != 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    printf("%lld\n", r);
    return 0;
}
