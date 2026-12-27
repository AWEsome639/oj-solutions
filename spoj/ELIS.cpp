#include <bits/stdc++.h>
// Longest Increasing Subsequence (O(N log N)) using patience sorting

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) std::cin >> a[i];

    std::vector<int> lis;
    for (int x : a) {
        // Find the first element >= x in lis
        auto it = std::lower_bound(lis.begin(), lis.end(), x);
        if (it == lis.end()) {
            lis.push_back(x);
        } else if (*it > x) {
            *it = x;
        } else if (*it == x) {
            // Strictly increasing: skip equal elements
            continue;
        }
    }
    std::cout << lis.size() << '\n';
    return 0;
}
