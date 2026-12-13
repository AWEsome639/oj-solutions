#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    int B = 1 << k;
    int mask = B - 1;
    int states = 1 << (k - 1);
    int sw = states - 1;
    long long ans = 0;
    for (int x = 0; x < (1 << B); x++) {
        long long dp[8], ndp[8];
        for (int w = 0; w < states; w++) dp[w] = 0;
        dp[0] = 1;
        for (int i = 0; i < n; i++) {
            for (int w = 0; w < states; w++) ndp[w] = 0;
            for (int w = 0; w < states; w++) {
                if (dp[w] == 0) continue;
                for (int b = 0; b <= 1; b++) {
                    if (i < B) {
                        int xb = (x >> i) & 1;
                        if (b != xb) continue;
                    }
                    if (i >= k - 1) {
                        int t = ((w << 1) | b) & mask;
                        if (((x >> t) & 1) == 0) continue;
                    }
                    int nw = ((w << 1) | b) & sw;
                    ndp[nw] += dp[w];
                    if (ndp[nw] >= MOD) ndp[nw] -= MOD;
                }
            }
            for (int w = 0; w < states; w++) dp[w] = ndp[w];
        }
        for (int w = 0; w < states; w++) {
            ans += dp[w];
            if (ans >= MOD) ans -= MOD;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(2^(2^k) * n * 2), Memory: O(2^(k-1))
