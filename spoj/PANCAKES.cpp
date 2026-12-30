#include <cstdio>
int main() {
    int N, R;
    while (scanf("%d %d", &N, &R) == 2) {
        if (N == 0 && R == 0) break;
        long long bought[55];
        for (int i = 0; i < N; i++) scanf("%lld", &bought[i]);
        int bestIdx = 0;
        long long bestVal = -1;
        for (int r = 0; r < R; r++) {
            long long need[55];
            for (int i = 0; i < N; i++) scanf("%lld", &need[i]);
            long long val = -1;
            bool any = false;
            for (int i = 0; i < N; i++) {
                if (need[i] == 0) continue;
                any = true;
                long long v = bought[i] * 10 / need[i];
                if (val < 0 || v < val) val = v;
            }
            if (!any) val = 0;
            if (val > bestVal) { bestVal = val; bestIdx = r + 1; }
        }
        printf("%d %lld\n", bestIdx, bestVal);
    }
    return 0;
}
