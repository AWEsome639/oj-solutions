#include <bits/stdc++.h>
// Simple time calculation in 24-hour format
int main() {
    int A, B;
    std::cin >> A >> B;
    // Add B hours to A, wrap around 24
    int result = (A + B) % 24;
    std::cout << result << std::endl;
    return 0;
}
