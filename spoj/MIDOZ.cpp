#include <bits/stdc++.h>
// MIDOZ - Mid Autumn festival candies
// For each test case, for each candy type, compute how many kids can get K candies of that type
// Sum over all types

int main() {
    int T;
    std::cin >> T;
    while (T--) {
        int N, K;
        std::cin >> N >> K;
        int res = 0;
        for (int i = 0; i < N; ++i) {
            int c;
            std::cin >> c;
            res += c / K;
        }
        std::cout << res << '\n';
    }
    return 0;
}
