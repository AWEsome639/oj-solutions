#include <bits/stdc++.h>
// Abbreviate a word as per the i18n rule

int main() {
    std::string s;
    std::cin >> s;
    int n = s.size();
    // Output: first letter + (n-2) + last letter
    std::cout << s[0] << (n - 2) << s[n - 1] << std::endl;
    return 0;
}
