#include <bits/stdc++.h>
using namespace std;
static int isqrtExact(int x) {
    int r = (int)(sqrt((double)x) + 0.5);
    while (1LL * (r + 1) * (r + 1) <= x) ++r;
    while (1LL * r * r > x) --r;
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int sa = isqrtExact(a), sb = isqrtExact(b);
        if (sa >= sb) { puts("0"); continue; }
        int and_val = -1, xor_val = 0;
        for (int k = sa; k < sb; ++k) {
            int diff = 2 * k + 1;
            and_val &= diff;
            xor_val ^= diff;
        }
        printf("%d\n", and_val & xor_val);
    }
    return 0;
}
