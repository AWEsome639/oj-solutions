#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
static const int MAXM = 1 << 20;
static ull dp[MAXM];
static unsigned char pc_[MAXM];

int main() {
    for (int i = 1; i < MAXM; i++) pc_[i] = (unsigned char)(pc_[i >> 1] + (i & 1));
    int c;
    if (scanf("%d", &c) != 1) return 0;
    while (c--) {
        int n;
        scanf("%d", &n);
        vector<unsigned int> like(n, 0);
        for (int i = 0; i < n; i++) {
            unsigned int m = 0;
            for (int j = 0; j < n; j++) {
                int v;
                scanf("%d", &v);
                if (v) m |= (1u << j);
            }
            like[i] = m;
        }
        int full = (1 << n) - 1;
        for (int mask = 0; mask <= full; mask++) dp[mask] = 0;
        dp[0] = 1;
        for (int mask = 0; mask < full; mask++) {
            ull ways = dp[mask];
            if (!ways) continue;
            int i = pc_[mask];
            unsigned int freeBits = like[i] & (unsigned int)(~mask) & (unsigned int)full;
            while (freeBits) {
                unsigned int bit = freeBits & (~freeBits + 1u);
                dp[mask | (int)bit] += ways;
                freeBits -= bit;
            }
        }
        printf("%llu\n", dp[full]);
    }
    return 0;
}
