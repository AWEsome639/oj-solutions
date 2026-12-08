// UOJ #1 A + B Problem
// Standard I/O: one line with two integers a and b (0 <= a, b <= 1e9),
// print their sum.
//
// Why long long instead of int:
//   the stated maximum sum is 2 * 10^9 = 2,000,000,000, which still fits
//   in signed 32-bit (INT_MAX = 2,147,483,647), so int would pass the
//   stated limits. long long costs nothing here and removes the overflow
//   question for any extra test whose values exceed the stated range.
// Algorithm: read exactly two integers, print a + b followed by '\n'.
//   No clamping and no special cases: the value is printed verbatim.
// Complexity: O(1) time, O(1) memory.

#include <cstdio>

int main() {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 2) {
        return 0;
    }
    printf("%lld\n", a + b);
    return 0;
}
