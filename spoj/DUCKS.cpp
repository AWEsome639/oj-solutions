#include <bits/stdc++.h>
// DUCKS - DUCKY
// For each string, scan left to right:
// - If '.', skip
// - If 'D','u','c','k','y', collect (order doesn't matter)
// - If any other char, stop and fail
// At end, if all 5 letters collected, output "DUCKY IS HERE!", else "NO DUCKY!"

int main() {
    int T;
    std::cin >> T;
    std::cin.ignore(); // consume newline
    const std::string ducky = "Ducky";
    for (int t = 0; t < T; ++t) {
        std::string s;
        std::getline(std::cin, s);
        std::set<char> need(ducky.begin(), ducky.end());
        bool fail = false;
        for (char ch : s) {
            if (ch == '.') continue;
            if (ducky.find(ch) != std::string::npos) {
                need.erase(ch);
                if (need.empty()) break; // all collected, can stop early
            } else {
                fail = true;
                break;
            }
        }
        if (!fail && need.empty()) {
            std::cout << "DUCKY IS HERE!" << std::endl;
        } else {
            std::cout << "NO DUCKY!" << std::endl;
        }
    }
    return 0;
}
