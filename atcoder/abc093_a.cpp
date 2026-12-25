#include <bits/stdc++.h>
// Check if input string is a permutation of "abc"
int main() {
    std::string S;
    std::cin >> S;
    std::string T = "abc";
    std::sort(S.begin(), S.end());
    std::sort(T.begin(), T.end());
    if (S == T) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
    return 0;
}
