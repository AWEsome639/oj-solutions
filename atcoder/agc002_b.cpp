#include <cstdio>
#include <vector>

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    std::vector<long long> cnt(N + 1, 1);
    std::vector<char> maybe(N + 1, 0);
    maybe[1] = 1;
    while (M--) {
        int x, y;
        scanf("%d %d", &x, &y);
        --cnt[x];
        ++cnt[y];
        if (maybe[x]) {
            if (cnt[x] == 0) maybe[x] = 0;
            maybe[y] = 1;
        }
    }
    int ans = 0;
    for (int i = 1; i <= N; ++i)
        if (maybe[i]) ++ans;
    printf("%d\n", ans);
    return 0;
}
