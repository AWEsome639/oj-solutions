#include <bits/stdc++.h>
// Simple solution: sort prices, sum the K smallest
int main() {
    int N, K;
    std::cin >> N >> K;
    std::vector<int> p(N);
    for (int i = 0; i < N; ++i) std::cin >> p[i];
    std::sort(p.begin(), p.end());
    int ans = 0;
    for (int i = 0; i < K; ++i) ans += p[i];
    std::cout << ans << std::endl;
    return 0;
}
