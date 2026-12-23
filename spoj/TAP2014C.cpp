#include <bits/stdc++.h>
using namespace std;
struct PairInfo { long long sx, sy, dx, dy; };
static long long gcdll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<long long> X(N), Y(N);
    for (int i = 0; i < N; ++i) scanf("%lld %lld", &X[i], &Y[i]);
    vector<PairInfo> v;
    v.reserve((long long)N * (N - 1) / 2);
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            long long dx = X[i] - X[j], dy = Y[i] - Y[j];
            long long g = gcdll(dx, dy);
            dx /= g; dy /= g;
            if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }
            v.push_back({X[i] + X[j], Y[i] + Y[j], dx, dy});
        }
    }
    sort(v.begin(), v.end(), [](const PairInfo &a, const PairInfo &b) {
        if (a.sx != b.sx) return a.sx < b.sx;
        if (a.sy != b.sy) return a.sy < b.sy;
        if (a.dx != b.dx) return a.dx < b.dx;
        return a.dy < b.dy;
    });
    long long ans = 0;
    int M = (int)v.size();
    for (int i = 0; i < M; ) {
        int j = i;
        while (j < M && v[j].sx == v[i].sx && v[j].sy == v[i].sy) ++j;
        long long k = j - i;
        ans += k * (k - 1) / 2;
        int a = i;
        while (a < j) {
            int b = a;
            while (b < j && v[b].dx == v[a].dx && v[b].dy == v[a].dy) ++b;
            long long c = b - a;
            ans -= c * (c - 1) / 2;
            a = b;
        }
        i = j;
    }
    printf("%lld\n", ans);
    return 0;
}
