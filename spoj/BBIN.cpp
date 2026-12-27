#include <bits/stdc++.h>
// BBIN - Binary search
// For each query, output the 0-based index of the FIRST occurrence of x, or -1 if not present.

int main() {
    int N, Q;
    std::cin >> N >> Q;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) std::cin >> a[i];
    while (Q--) {
        int x;
        std::cin >> x;
        // lower_bound returns iterator to first element >= x
        auto it = std::lower_bound(a.begin(), a.end(), x);
        if (it != a.end() && *it == x)
            std::cout << (it - a.begin()) << '\n';
        else
            std::cout << -1 << '\n';
    }
    return 0;
}
