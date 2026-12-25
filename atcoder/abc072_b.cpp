#include <bits/stdc++.h>
// Extract characters at odd positions (1-based) from input string
int main() {
    std::string s;
    std::cin >> s;
    std::string res;
    // Loop through the string, step by 2 to get odd positions (0-based index)
    for (size_t i = 0; i < s.size(); i += 2) {
        res += s[i];
    }
    std::cout << res << std::endl;
    return 0;
}
