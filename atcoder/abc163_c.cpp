#include <bits/stdc++.h>
// Count immediate subordinates for each member

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::vector<int> cnt(N + 1, 0); // cnt[i]: number of immediate subordinates of member i

    for (int i = 2; i <= N; ++i) {
        int a;
        std::cin >> a;
        ++cnt[a];
    }

    for (int i = 1; i <= N; ++i) {
        std::cout << cnt[i] << '\n';
    }
    return 0;
}
