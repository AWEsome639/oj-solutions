#include <bits/stdc++.h>
// Count the number of unique strings in the input

int main() {
    int N;
    std::cin >> N;
    std::set<std::string> kinds;
    for (int i = 0; i < N; ++i) {
        std::string s;
        std::cin >> s;
        kinds.insert(s);
    }
    std::cout << kinds.size() << std::endl;
    return 0;
}
