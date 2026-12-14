#include <bits/stdc++.h>
using namespace std;

// Move from a to b with steps +1 or +2; cannot land on a multiple of c.
// Min number of signals.

int main() {
    long long a, b, c;
    scanf("%lld %lld %lld", &a, &b, &c);

    long long d = b - a;
    // forbidden multiples strictly inside (a, b)
    long long lo = (a + 1 + c - 1) / c;      // ceil((a+1)/c)
    long long hi = (b - 1) / c;             // floor((b-1)/c)
    long long k = 0;
    if (hi >= lo) k = hi - lo + 1;

    if (k == 0) {
        printf("%lld\n", (d + 1) / 2);
        return 0;
    }

    long long f1 = lo * c;
    long long fk = hi * c;

    long long left = f1 - 1 - a;
    long long right = b - fk - 1;
    long long mid = c - 2;

    long long ans = 0;
    ans += (left + 1) / 2;
    ans += k;                                   // forced +2 jumps over multiples
    ans += (k - 1) * ((mid + 1) / 2);
    ans += (right + 1) / 2;

    printf("%lld\n", ans);
    return 0;
}

// Time: O(1), Memory: O(1)
