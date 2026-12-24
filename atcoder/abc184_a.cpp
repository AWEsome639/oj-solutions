#include <bits/stdc++.h>
// Determinant of 2x2 matrix
// Input: a b
//        c d
// Output: ad - bc

int main() {
    int a, b, c, d;
    std::cin >> a >> b >> c >> d;
    int det = a * d - b * c;
    std::cout << det << std::endl;
    return 0;
}
