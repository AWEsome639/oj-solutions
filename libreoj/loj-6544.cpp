#include <cstdio>
#include <unordered_map>

const int PMAX = 2005;

long long x[PMAX], y[PMAX];

long long normalize(long long dx, long long dy) {
    long long g = dx < 0 ? -dx : dx;
    long long h = dy < 0 ? -dy : dy;
    while (h) {
        long long t = g % h;
        g = h;
        h = t;
    }
    dx /= g;
    dy /= g;
    if (dx < 0 || (dx == 0 && dy < 0)) {
        dx = -dx;
        dy = -dy;
    }
    return (dx + 10005) * 40009LL + (dy + 10005);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &x[i], &y[i]);
    int best = 1;
    std::unordered_map<long long, int> cnt;
    cnt.reserve(4096);
    for (int i = 0; i < n; ++i) {
        cnt.clear();
        int local = 0;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            long long key = normalize(x[j] - x[i], y[j] - y[i]);
            int c = ++cnt[key];
            if (c > local) local = c;
        }
        if (local + 1 > best) best = local + 1;
    }
    printf("%d\n", best);
    return 0;
}
