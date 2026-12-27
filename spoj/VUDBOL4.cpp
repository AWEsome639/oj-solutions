#include <bits/stdc++.h>
// VUDBOL4 - New iPad icon resolution
// For each test case: read N, then N lines of N chars ('0'/'1')
// Output: each pixel replaced by 2x2 block (double width and height)
// No blank lines between test cases

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    while (true) {
        int N;
        std::cin >> N;
        if (N == 0) break;
        std::vector<std::string> img(N);
        for (int i = 0; i < N; ++i) {
            std::cin >> img[i];
        }
        for (int i = 0; i < N; ++i) {
            std::string line;
            for (int j = 0; j < N; ++j) {
                line += img[i][j];
                line += img[i][j];
            }
            std::cout << line << '\n' << line << '\n';
        }
    }
    return 0;
}
