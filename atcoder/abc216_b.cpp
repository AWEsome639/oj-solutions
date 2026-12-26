#include <bits/stdc++.h>
// Simple duplicate name checker

int main() {
    int N;
    std::cin >> N;
    std::set<std::pair<std::string, std::string>> names;
    bool found = false;
    for (int i = 0; i < N; ++i) {
        std::string s, t;
        std::cin >> s >> t;
        auto p = std::make_pair(s, t);
        if (names.count(p)) {
            found = true;
        }
        names.insert(p);
    }
    std::cout << (found ? "Yes" : "No") << std::endl;
    return 0;
}
