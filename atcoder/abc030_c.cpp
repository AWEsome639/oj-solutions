#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N, M;
    long long X, Y;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    if (scanf("%lld %lld", &X, &Y) != 2) return 0;
    std::vector<long long> a(N), b(M);
    for (int i = 0; i < N; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < M; ++i) scanf("%lld", &b[i]);
    long long cur = 0;
    int i = 0, j = 0, ans = 0;
    while (true) {
        while (i < N && a[i] < cur) ++i;
        if (i >= N) break;
        long long arriveB = a[i] + X;
        ++i;
        while (j < M && b[j] < arriveB) ++j;
        if (j >= M) break;
        cur = b[j] + Y;
        ++j;
        ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
