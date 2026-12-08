#include <cstdio>

char g[105][105];

int main() {
    int R, C, K;
    if (scanf("%d %d %d", &R, &C, &K) != 3) return 0;
    for (int i = 0; i < R; ++i) if (scanf("%s", g[i]) != 1) return 0;

    if (K == 1) {
        long long ans = 0;
        for (int i = 0; i < R; ++i)
            for (int j = 0; j < C; ++j)
                if (g[i][j] == '.') ++ans;
        printf("%lld\n", ans);
        return 0;
    }

    long long ans = 0;
    for (int i = 0; i < R; ++i) {
        int run = 0;
        for (int j = 0; j < C; ++j) {
            if (g[i][j] == '.') ++run;
            else { if (run >= K) ans += run - K + 1; run = 0; }
        }
        if (run >= K) ans += run - K + 1;
    }
    for (int j = 0; j < C; ++j) {
        int run = 0;
        for (int i = 0; i < R; ++i) {
            if (g[i][j] == '.') ++run;
            else { if (run >= K) ans += run - K + 1; run = 0; }
        }
        if (run >= K) ans += run - K + 1;
    }
    printf("%lld\n", ans);
    return 0;
}
