#include <bits/stdc++.h>
// Find the missing digit from 0-9 in a 9-digit string

int main() {
    std::string S;
    std::cin >> S;
    // Sum of digits 0..9 is 45
    int sum = 0;
    for(char c : S) {
        sum += c - '0';
    }
    std::cout << 45 - sum << std::endl;
    return 0;
}
