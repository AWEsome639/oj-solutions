#include <bits/stdc++.h>
// Horizon Distance Problem
// Input: integer H (1 <= H <= 1e5)
// Output: sqrt(H * (12800000 + H)), with high precision

int main() {
    int H;
    std::cin >> H;
    double ans = std::sqrt(H * (12800000.0 + H));
    std::cout << std::fixed << std::setprecision(10) << ans << std::endl;
    return 0;
}
