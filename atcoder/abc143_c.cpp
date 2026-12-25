#include <bits/stdc++.h>
// Count the number of groups of consecutive different characters

int main() {
    int N;
    std::string S;
    std::cin >> N >> S;
    int count = 1; // At least one group
    for (int i = 1; i < N; ++i) {
        if (S[i] != S[i-1]) {
            ++count;
        }
    }
    std::cout << count << '\n';
    return 0;
}
