#include <bits/stdc++.h>
using namespace std;
typedef __uint128_t u128;
static u128 dp[101][2][100];
int main() {
    dp[1][0][0] = 1;
    dp[1][1][0] = 1;
    for (int len = 2; len <= 100; ++len) {
        for (int k = 0; k < len; ++k) {
            u128 val0 = 0, val1 = 0;
            if (k <= len - 2) {
                val0 = dp[len - 1][0][k] + dp[len - 1][1][k];
                val1 = dp[len - 1][0][k];
            }
            if (k > 0) val1 += dp[len - 1][1][k - 1];
            dp[len][0][k] = val0;
            dp[len][1][k] = val1;
        }
    }
    int P;
    if (scanf("%d", &P) != 1) return 0;
    string out;
    while (P--) {
        int id, n, k;
        scanf("%d %d %d", &id, &n, &k);
        unsigned long long ans = 0;
        if (k >= 0 && k <= n - 1) ans = (unsigned long long)(dp[n][0][k] + dp[n][1][k]);
        out += to_string(id) + " " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
