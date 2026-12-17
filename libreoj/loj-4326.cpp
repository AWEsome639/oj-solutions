#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000000007;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> c(m + 3, 0);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        c[x]++;
    }

    // dp[lp][lc]: values 1..i-2 fully used, lp copies of i-1 remain,
    // lc copies of i remain, and all same-value triples of i-1 are already decided.
    // At layer i we first decide how many (i,i,i) triples to take (lc -> lc-3),
    // then every remaining copy of i-1 is forced to form (i-1,i,i+1).
    int cols = c[1] + 1;
    vector<int> dp(1 * cols, 0);
    dp[c[1]] = 1;  // layer i = 1: lp = 0, lc = c[1]

    for (int i = 1; i <= m; i++) {
        int lpMax = c[i - 1];  // c[0] = 0 for i = 1
        // Use same-value triples (i,i,i): dp[lp][lc] += dp[lp][lc+3].
        for (int lp = 0; lp <= lpMax; lp++) {
            int base = lp * cols;
            for (int lc = c[i] - 3; lc >= 0; lc--) {
                int v = dp[base + lc] + dp[base + lc + 3];
                if (v >= MOD) v -= MOD;
                dp[base + lc] = v;
            }
        }

        if (i == m) {
            printf("%d\n", dp[0]);
            return 0;
        }

        // Consume all remaining i-1 copies in triples (i-1, i, i+1).
        int nextCols = c[i + 1] + 1;
        vector<int> ndp((size_t)(c[i] + 1) * nextCols, 0);
        for (int lp = 0; lp <= lpMax; lp++) {
            int base = lp * cols;
            for (int lc = lp; lc <= c[i]; lc++) {
                int val = dp[base + lc];
                if (val == 0) continue;
                if (lp > c[i + 1]) continue;
                int nlp = lc - lp;
                int nlc = c[i + 1] - lp;
                int &ref = ndp[(size_t)nlp * nextCols + nlc];
                ref += val;
                if (ref >= MOD) ref -= MOD;
            }
        }
        dp.swap(ndp);
        cols = nextCols;
    }
    return 0;
}
