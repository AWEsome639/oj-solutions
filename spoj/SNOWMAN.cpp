#include <bits/stdc++.h>
// SNOWMAN - Snowman
// For each test case, given a (<=500000), compute floor(height) of snowman
// Volume: (129/48)*pi*R^3 = a
// Height: 9R/2
// R^3 = a * 48 / (129*pi)
// R = cbrt(a * 48 / (129*pi))
// height = 4.5 * R

int main() {
    int t;
    std::cin >> t;
    const long double pi = acosl(-1.0L);
    for (int i = 0; i < t; ++i) {
        long long a;
        std::cin >> a;
        long double num = a * 48.0L;
        long double denom = 129.0L * pi;
        long double R = cbrtl(num / denom);
        long double height = 4.5L * R;
        // Add a tiny epsilon to avoid floating point issues near integer boundaries
        long long ans = (long long)floorl(height + 1e-12L);
        std::cout << ans << '\n';
    }
    return 0;
}
