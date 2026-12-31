#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int N;
    long long D;
    if (scanf("%d %lld", &N, &D) != 2) return 0;
    std::vector<std::pair<long long, long long> > w(N);
    for (int i = 0; i < N; ++i) {
        long long l, r;
        scanf("%lld %lld", &l, &r);
        w[i] = std::make_pair(r, l);
    }
    std::sort(w.begin(), w.end());
    long long ans = 0, cover = 0;
    for (int i = 0; i < N; ++i) {
        long long l = w[i].second, r = w[i].first;
        if (ans == 0 || l > cover) {
            ++ans;
            cover = r + D - 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
