#include <bits/stdc++.h>
// Simple simulation with cycle detection

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N + 1); // 1-based indexing
    for (int i = 1; i <= N; ++i) {
        std::cin >> a[i];
    }
    int cur = 1;
    int cnt = 0;
    std::vector<bool> visited(N + 1, false);
    while (true) {
        if (cur == 2) {
            std::cout << cnt << '\n';
            return 0;
        }
        if (visited[cur]) {
            std::cout << -1 << '\n';
            return 0;
        }
        visited[cur] = true;
        cur = a[cur];
        ++cnt;
    }
}
