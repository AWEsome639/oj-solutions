#include <bits/stdc++.h>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    if (!(std::cin >> T)) return 0;
    while (T--) {
        long long H, M;
        if (!(std::cin >> H >> M)) break;
        long long a = (H % 12) * 30 % 360;
        long long b = (M % 60) * 6 % 360;
        long long d = std::llabs(a - b);
        long long ans = std::min(d, 360 - d);
        std::cout << ans << '\n';
    }
    return 0;
}
