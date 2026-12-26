#include <bits/stdc++.h>
// Count the number of distinct sticks, considering a stick and its reverse as the same.

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::set<std::string> sticks;

    for (int i = 0; i < N; ++i) {
        std::string s;
        std::cin >> s;
        std::string rev = s;
        std::reverse(rev.begin(), rev.end());
        if (rev < s) s = rev;
        sticks.insert(s);
    }

    std::cout << sticks.size() << '\n';
    return 0;
}
