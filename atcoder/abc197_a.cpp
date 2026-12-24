#include <bits/stdc++.h>
// Move the first character of a 3-letter string to the end

int main() {
    std::string S;
    std::cin >> S;
    // S has length 3
    std::cout << S.substr(1,2) + S[0] << std::endl;
    return 0;
}
