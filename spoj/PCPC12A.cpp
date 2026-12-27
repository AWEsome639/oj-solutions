#include <bits/stdc++.h>
// PCPC12A - Midpoint
// For each line, compute the integer midpoint of (X1,Y1) and (X2,Y2)

int main() {
    int N;
    std::cin >> N;
    while (N--) {
        long long x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        long long mx = (x1 + x2) / 2;
        long long my = (y1 + y2) / 2;
        std::cout << mx << " " << my << "\n";
    }
    return 0;
}
