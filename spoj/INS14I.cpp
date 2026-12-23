#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __int128 i128;
static ull isqrt8(ull v) {
    ull r = (ull)sqrtl((long double)v);
    while ((i128)(r + 1) * (r + 1) <= (i128)v) ++r;
    while ((i128)r * r > (i128)v) --r;
    return r;
}
// floor(j * (3 + 2*sqrt(2))) = 3j + floor(sqrt(8 j^2))
static ull beatty(ull j) {
    ull v = 8ULL * j * j;
    return 3ULL * j + isqrt8(v);
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ull N;
        scanf("%llu", &N);
        if (N == 0) { out += "4\n"; continue; }
        ull lo = 0, hi = N / 5 + 2;
        while (lo < hi) {
            ull mid = lo + (hi - lo) / 2;
            if (beatty(mid) >= N) hi = mid; else lo = mid + 1;
        }
        out += (beatty(lo) == N) ? "4\n" : "5\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
