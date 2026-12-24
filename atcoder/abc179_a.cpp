#include <bits/stdc++.h>
// Taknese plural form generator
// If word ends with 's', append "es", else append "s"
int main() {
    std::string S;
    std::cin >> S;
    if (!S.empty() && S.back() == 's') {
        std::cout << S << "es" << std::endl;
    } else {
        std::cout << S << "s" << std::endl;
    }
    return 0;
}
