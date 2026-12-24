#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const ull MASK_ODD = 0x5555555555555555ULL;
    const ull MASK_EVEN = 0xAAAAAAAAAAAAAAAAULL;
    while (T--) {
        ull M, N;
        int K;
        scanf("%llu %llu %d", &M, &N, &K);
        long long ans = 0;
        for (ull x = M; ; ++x) {
            int a = __builtin_popcountll(x & MASK_ODD);
            int b = __builtin_popcountll(x & MASK_EVEN);
            if (abs(a - b) == K) ++ans;
            if (x == N) break;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
