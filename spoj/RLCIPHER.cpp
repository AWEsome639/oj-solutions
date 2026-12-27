#include <bits/stdc++.h>
// RLCIPHER - Robert Langdon & Cipher
// For each x:
//   if x < 0: output x
//   else:
//     if x == 1 or x == 5: output -3
//     else if x == 2: output -2
//     else: output -4

int main() {
    int T;
    std::cin >> T;
    while (T--) {
        int N;
        std::cin >> N;
        for (int i = 0; i < N; ++i) {
            int x;
            std::cin >> x;
            if (x < 0) {
                std::cout << x;
            } else if (x == 1 || x == 5) {
                std::cout << -3;
            } else if (x == 2) {
                std::cout << -2;
            } else {
                std::cout << -4;
            }
            if (i + 1 < N) std::cout << ' ';
        }
        std::cout << '\n';
    }
    return 0;
}
