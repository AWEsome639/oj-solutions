#include <cstdio>
#include <vector>

int main() {
    int K;
    if (scanf("%d", &K) != 1) return 0;
    std::vector<long long> q;
    q.reserve(200005);
    for (int d = 1; d <= 9; ++d) q.push_back(d);
    long long ans = 0;
    size_t head = 0;
    for (int i = 1; i <= K; ++i) {
        long long x = q[head++];
        ans = x;
        int d = (int)(x % 10);
        if (d - 1 >= 0) q.push_back(x * 10 + (d - 1));
        q.push_back(x * 10 + d);
        if (d + 1 <= 9) q.push_back(x * 10 + (d + 1));
    }
    printf("%lld\n", ans);
    return 0;
}
