#include <bits/stdc++.h>
// Check if all characters in the string are unique

int main() {
    std::string S;
    std::cin >> S;
    // Use a boolean array to track seen characters
    bool seen[26] = {false};
    for(char c : S) {
        int idx = c - 'a';
        if(seen[idx]) {
            std::cout << "no\n";
            return 0;
        }
        seen[idx] = true;
    }
    std::cout << "yes\n";
    return 0;
}
