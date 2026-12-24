#include <bits/stdc++.h>
// Check if a string is "wonderful" as per the problem statement

int main() {
    std::string S;
    std::cin >> S;

    bool has_upper = false;
    bool has_lower = false;
    std::set<char> seen;

    for (char c : S) {
        if ('A' <= c && c <= 'Z') has_upper = true;
        if ('a' <= c && c <= 'z') has_lower = true;
        if (seen.count(c)) {
            // Duplicate character found
            std::cout << "No\n";
            return 0;
        }
        seen.insert(c);
    }

    if (has_upper && has_lower) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }

    return 0;
}
