#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static int P[100005];
static long long C[100005];
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n; long long M;
        if (scanf("%d %lld", &n, &M) != 2) break;
        long long hi = 0;
        for (int i = 0; i < n; ++i) { scanf("%d %lld", &P[i], &C[i]); if (P[i] > hi) hi = P[i]; }
        long long lo = 0; hi = hi + M;
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            __int128 cost = 0;
            bool over = false;
            for (int i = 0; i < n; ++i) {
                if ((long long)P[i] < mid) {
                    cost += (__int128)(mid - P[i]) * C[i];
                    if (cost > (__int128)M) { over = true; break; }
                }
            }
            if (!over) lo = mid; else hi = mid - 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
