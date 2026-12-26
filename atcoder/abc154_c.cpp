#include <bits/stdc++.h>
// Check if all elements in the sequence are pairwise distinct

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }
    // Use unordered_set to check for duplicates
    std::unordered_set<int> seen;
    for(int i = 0; i < N; ++i) {
        if(seen.count(A[i])) {
            std::cout << "NO" << std::endl;
            return 0;
        }
        seen.insert(A[i]);
    }
    std::cout << "YES" << std::endl;
    return 0;
}
