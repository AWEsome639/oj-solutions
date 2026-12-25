#include <bits/stdc++.h>
// Simple balance scale comparison
// Input: four integers A B C D
// Output: "Left", "Balanced", or "Right" according to the sum comparison

int main() {
    int A, B, C, D;
    std::cin >> A >> B >> C >> D;
    int left = A + B;
    int right = C + D;
    if (left > right) {
        std::cout << "Left" << std::endl;
    } else if (left == right) {
        std::cout << "Balanced" << std::endl;
    } else {
        std::cout << "Right" << std::endl;
    }
    return 0;
}
