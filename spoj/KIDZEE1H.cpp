#include <bits/stdc++.h>

int main() {
    int T;
    if (!(std::cin >> T)) {
        return 0;
    }
    for (int tc = 1; tc <= T; ++tc) {
        int D, H;
        std::cin >> D >> H;
        std::cout << "Case " << tc << ":" << "\n";
        for (int i = 1; i <= H; ++i) {
            std::string line(static_cast<std::size_t>(i), static_cast<char>('0' + D));
            std::cout << line << "\n";
        }
    }
    return 0;
}
