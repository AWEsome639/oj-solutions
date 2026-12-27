#include <bits/stdc++.h>
// BBIN2 - Binary search last occurrence
// For each query, output the 0-based index of the last occurrence of x, or -1 if not present.

int main() {
    int N, Q;
    std::cin >> N >> Q;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) std::cin >> a[i];
    while (Q--) {
        int x;
        std::cin >> x;
        // Find the first element greater than x
        auto it = std::upper_bound(a.begin(), a.end(), x);
        if (it == a.begin() || *(it - 1) != x) {
            std::cout << -1 << '\n';
        } else {
            std::cout << (it - a.begin() - 1) << '\n';
        }
    }
    return 0;
}
