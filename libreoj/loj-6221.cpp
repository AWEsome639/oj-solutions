#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;

typedef unsigned long long u64;

static u64 isqrt(u64 v) {
    u64 r = (u64)sqrtl((long double)v);
    while ((r + 1) * (r + 1) <= v) ++r;
    while (r * r > v) --r;
    return r;
}

int main() {
    u64 N;
    scanf("%llu", &N);
    int lim = (int)cbrt((double)N) + 3;
    if (lim < 1) lim = 1;
    vector<char> sf(lim + 1, 1);
    for (int p = 2; (long long)p * p <= lim; ++p) {
        int q = p * p;
        for (int x = q; x <= lim; x += q) sf[x] = 0;
    }
    u64 cnt = 0, sum = 0;
    for (int b = 1; b <= lim; ++b) {
        if (!sf[b]) continue;
        u64 b3 = (u64)b * b * b;
        if (b3 > N) break;
        u64 a = isqrt(N / b3);
        cnt += a;
        u64 s = a * (a + 1) / 2;
        s = s * (2 * a + 1) / 3;
        sum += b3 * s;
    }
    printf("%llu\n%llu\n", cnt, sum);
    return 0;
}
