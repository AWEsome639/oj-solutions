// Luogu P1720 - Fibonacci price (the closed form given is Binet formula).
// Use the integer recurrence F(0)=0, F(1)=1 and print with two decimals.
// Constraints: 0 <= n <= 48, so F(48) fits in a 64-bit signed integer.
#include <cstdio>

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        long long c = a + b;
        a = b;
        b = c;
    }
    printf("%.2f\n", (double)a);
    return 0;
}
