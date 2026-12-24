#include <bits/stdc++.h>
// Lexicographically smallest permutation of a string

int main() {
    std::string S;
    std::cin >> S;
    std::sort(S.begin(), S.end());
    std::cout << S << '\n';
    return 0;
}
