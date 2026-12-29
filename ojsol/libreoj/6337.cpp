#include <bits/stdc++.h>
using namespace std;

// LOJ 6337 Function
// Coupon collector: f(n) draws expected = n * H_n, rounded to nearest integer.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    const double GAMMA = 0.5772156649015329;
    double H;
    if (n <= 1000000) {
        H = 0.0;
        for (long long k = 1; k <= n; ++k) H += 1.0 / (double)k;
    } else {
        double inv = 1.0 / (double)n;
        double inv2 = inv * inv;
        H = log((double)n) + GAMMA + 0.5 * inv
            - 1.0 / 12.0 * inv2
            + 1.0 / 120.0 * inv2 * inv2;
    }

    double E = (double)n * H;
    unsigned long long ans = (unsigned long long)floor(E + 0.5);
    cout << ans << '\n';
    return 0;
}
