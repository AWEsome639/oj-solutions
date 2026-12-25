#include <bits/stdc++.h>
// Simple voting tally program

int main() {
    int N;
    std::cin >> N;
    std::map<std::string, int> count;
    for (int i = 0; i < N; ++i) {
        std::string s;
        std::cin >> s;
        ++count[s];
    }
    int max_count = 0;
    for (const auto& p : count) {
        if (p.second > max_count) {
            max_count = p.second;
        }
    }
    std::vector<std::string> result;
    for (const auto& p : count) {
        if (p.second == max_count) {
            result.push_back(p.first);
        }
    }
    std::sort(result.begin(), result.end());
    for (const auto& s : result) {
        std::cout << s << '\n';
    }
    return 0;
}
