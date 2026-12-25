#include <bits/stdc++.h>
// Algae growth simulation
// Input: r D x2000
// Output: x2001 ... x2010, one per line

int main() {
    int r, D, x;
    std::cin >> r >> D >> x;
    for (int i = 0; i < 10; ++i) {
        x = r * x - D;
        std::cout << x << '\n';
    }
    return 0;
}
