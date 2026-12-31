#include <cstdio>
#include <vector>
using namespace std;
const long long MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int S, C;
        if (scanf("%d %d", &S, &C) != 2) break;
        vector<long long> dp((size_t)S + 1, 0), nd((size_t)S + 1, 0);
        dp[0] = 1;
        for (int c = 0; c < C; c++) {
            for (int s = 0; s <= S; s++) {
                long long v = dp[s];
                if (s >= 1) v += dp[s - 1];
                if (s >= 2) v += dp[s - 2];
                nd[s] = v % MOD;
            }
            for (int s = 0; s <= S; s++) dp[s] = nd[s];
        }
        printf("%lld\n", dp[S] % MOD);
    }
    return 0;
}
