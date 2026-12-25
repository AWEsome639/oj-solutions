#include <bits/stdc++.h>
// Simple solution using unordered_map to count occurrences

int main() {
    int N;
    std::cin >> N;
    std::map<std::string, int> cnt;
    for (int i = 0; i < N; ++i) {
        std::string s;
        std::cin >> s;
        int c = cnt[s];
        if (c == 0) {
            std::cout << s << '\n';
        } else {
            std::cout << s << '(' << c << ')' << '\n';
        }
        ++cnt[s];
    }
    return 0;
}
