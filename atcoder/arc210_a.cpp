#include <cstdio>
#include <vector>

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    std::vector<long long> s(N, 0), best(N - 1, 0);
    std::vector<int> idx(Q), inc(Q);
    for (int t = 0; t < Q; ++t) {
        scanf("%d %d", &idx[t], &inc[t]);
    }
    // recompute cur incrementally: cur[i] = s[i]-s[i+1]
    std::vector<long long> cur(N - 1, 0);
    for (int t = 0; t < Q; ++t) {
        int p = idx[t] - 1;
        long long x = inc[t];
        s[p] += x;
        for (int i = p - 1; i <= p; ++i) {
            if (i < 0 || i >= N - 1) continue;
            cur[i] = s[i] - s[i + 1];
            if (cur[i] > best[i]) best[i] = cur[i];
        }
    }
    long long ans = 1, a = 1;
    for (int i = 0; i < N - 1; ++i) {
        long long gap = best[i] + 1;
        if (gap < 1) gap = 1;
        a += gap;
        ans += a;
    }
    printf("%lld\n", ans);
    return 0;
}
