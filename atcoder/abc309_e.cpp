#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    std::vector<int> par(N + 1, 0);
    for (int i = 2; i <= N; i++) scanf("%d", &par[i]);
    std::vector<int> cov(N + 1, -1);
    for (int i = 0; i < M; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (y > cov[x]) cov[x] = y;
    }
    long long ans = 0;
    for (int v = 1; v <= N; v++) {
        if (v >= 2 && cov[par[v]] > 0 && cov[par[v]] - 1 > cov[v]) cov[v] = cov[par[v]] - 1;
        if (cov[v] >= 0) ans++;
    }
    printf("%lld\n", ans);
    return 0;
}
