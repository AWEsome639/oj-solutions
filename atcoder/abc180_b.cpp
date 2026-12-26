#include <bits/stdc++.h>
// ASCII only comments

int main() {
    int N;
    std::cin >> N;
    long long manhattan = 0; // Manhattan distance sum
    long long chebyshev = 0; // Chebyshev distance max
    long double euclid_sq = 0; // Euclidean distance squared sum

    for (int i = 0; i < N; ++i) {
        int x;
        std::cin >> x;
        long long absx = std::abs(x);
        manhattan += absx;
        chebyshev = std::max(chebyshev, absx);
        euclid_sq += (long double)absx * absx;
    }

    // Output
    std::cout << manhattan << '\n';
    std::cout << std::fixed << std::setprecision(15) << std::sqrt(euclid_sq) << '\n';
    std::cout << chebyshev << '\n';

    return 0;
}
