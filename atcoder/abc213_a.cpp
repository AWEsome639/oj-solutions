#include <bits/stdc++.h>
// Solve for C such that A xor C = B, given 0 <= A,B <= 255
int main() {
    int A, B;
    std::cin >> A >> B;
    // Since A xor C = B, then C = A xor B
    int C = A ^ B;
    std::cout << C << std::endl;
    return 0;
}
