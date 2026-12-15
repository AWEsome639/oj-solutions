#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    cin >> a >> b;

    // Let d = y - x. If 2d - a = 0 and b - d^2 = 0,
    // every non-negative x gives a solution.
    if (a % 2 == 0) {
        long long d = a / 2;
        if (b == d * d) {
            cout << "inf" << '\n';
            return 0;
        }
    }

    // From y = x + d:
    // (2d - a) * x = b - d^2.
    // Only d <= max((a - 1) / 2, floor(sqrt(b))) can be valid.
    long long sb = (long long)sqrtl((long double)b);
    while ((sb + 1) * (sb + 1) <= b) ++sb;
    while (sb * sb > b) --sb;

    long long high = sb;
    if (a > 0) {
        high = max(high, (a - 1) / 2);
    }

    long long ans = 0;
    for (long long d = 0; d <= high; ++d) {
        long long den = 2 * d - a;
        if (den == 0) continue;

        long long num = b - d * d;
        long long x = num / den;

        if (x >= 0 && num - x * den == 0) {
            ++ans;
        }
    }

    cout << ans << '\n';
    return 0;
}
