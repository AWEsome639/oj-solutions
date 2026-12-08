// P5727 Collatz conjecture (hailstone) sequence
// Simulate from n until reaching 1, store every value, then print reversed.
// Pure ASCII source. C++14. No non-ASCII characters anywhere in this file.
#include <cstdio>

int main() {
    long long seq[100005];
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int len = 0;
    long long v = n;
    while (true) {
        seq[len++] = v;
        if (v == 1) break;
        if (v & 1LL) v = v * 3 + 1;
        else v = v / 2;
    }
    for (int i = len - 1; i >= 0; --i) {
        printf("%lld", seq[i]);
        if (i > 0) printf(" ");
    }
    printf("\n");
    return 0;
}
