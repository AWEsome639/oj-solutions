#include <bits/stdc++.h>
// Ball merging simulation
// Each ball is represented by its exponent A_i (since size is 2^A_i)
// Stack simulates the sequence, merging when top two exponents are equal

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    std::vector<int> stack;
    for (int i = 0; i < N; ++i) {
        stack.push_back(A[i]);
        // Merge as long as top two are equal
        while (stack.size() >= 2 && stack[stack.size()-1] == stack[stack.size()-2]) {
            int exp = stack.back();
            stack.pop_back();
            stack.pop_back();
            stack.push_back(exp + 1);
        }
    }

    std::cout << stack.size() << '\n';
    return 0;
}
