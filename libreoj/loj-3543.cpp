#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 505;
static const int MOD = 1000000007;
static int dp[MAXN][MAXN];
static int g[MAXN][MAXN];
static int h[MAXN][MAXN];
static int rowPref[MAXN][MAXN];
static int colSuf[MAXN][MAXN];
static int starStart[MAXN], starEnd[MAXN];
static char s[MAXN];

int main() {
    freopen("bracket.in", "r", stdin);
    freopen("bracket.out", "w", stdout);
    int n, K;
    if (scanf("%d%d", &n, &K) != 2) return 0;
    scanf("%s", s + 1);
    bool okOpen[MAXN], okClose[MAXN], okStar[MAXN];
    for (int i = 1; i <= n; ++i) {
        okOpen[i] = (s[i] == '(' || s[i] == '?');
        okClose[i] = (s[i] == ')' || s[i] == '?');
        okStar[i] = (s[i] == '*' || s[i] == '?');
    }
    for (int i = 1; i <= n; ++i) {
        if (okStar[i]) starStart[i] = (i > 1 && okStar[i - 1]) ? starStart[i - 1] : i;
        else starStart[i] = i + 1;
    }
    for (int i = n; i >= 1; --i) {
        if (okStar[i]) starEnd[i] = (i < n && okStar[i + 1]) ? starEnd[i + 1] : i;
        else starEnd[i] = i - 1;
    }
    for (int d = 1; d <= n; ++d) {
        for (int l = 1; l + d - 1 <= n; ++l) {
            int r = l + d - 1;
            int cur = 0;
            if (d >= 2 && okOpen[l] && okClose[r]) {
                if (r == l + 1) {
                    cur += 1;
                } else {
                    // (S)
                    if (r - l - 1 <= K && starEnd[l + 1] >= r - 1) {
                        cur += 1;
                        if (cur >= MOD) cur -= MOD;
                    }
                    // (A)
                    cur += g[l + 1][r - 1];
                    if (cur >= MOD) cur -= MOD;
                    // (SA)
                    cur += h[l + 1][r - 1];
                    if (cur >= MOD) cur -= MOD;
                    // (AS)
                    int iLow = l + 1;
                    if (r - K > iLow) iLow = r - K;
                    if (starStart[r - 1] > iLow) iLow = starStart[r - 1];
                    if (iLow <= r - 1) {
                        int start = iLow - 1;
                        if (start < l + 1) start = l + 1;
                        int hi = r - 2;
                        if (start <= hi) {
                            int val = rowPref[l + 1][hi];
                            if (start - 1 >= l + 1) {
                                val -= rowPref[l + 1][start - 1];
                                if (val < 0) val += MOD;
                            }
                            cur += val;
                            if (cur >= MOD) cur -= MOD;
                        }
                    }
                }
            }
            dp[l][r] = cur;
            int gv = cur;
            if (okOpen[l]) {
                for (int m = l + 1; m < r; ++m) {
                    int left = dp[l][m];
                    if (!left) continue;
                    int res = g[m + 1][r] + h[m + 1][r];
                    if (res >= MOD) res -= MOD;
                    gv = (gv + (int)((long long)left * res % MOD)) % MOD;
                }
            }
            g[l][r] = gv;
            // h[l][r]: star prefix [l, j-1] + valid A [j, r]
            int maxJ = starEnd[l] + 1;
            if (maxJ > l + K) maxJ = l + K;
            if (maxJ > r) maxJ = r;
            int hv = 0;
            if (maxJ >= l + 1) {
                hv = colSuf[l + 1][r];
                if (maxJ + 1 <= r) {
                    hv -= colSuf[maxJ + 1][r];
                    if (hv < 0) hv += MOD;
                }
            }
            h[l][r] = hv;
            int rp = gv;
            if (r > l) {
                rp += rowPref[l][r - 1];
                if (rp >= MOD) rp -= MOD;
            }
            rowPref[l][r] = rp;
            int cs = gv;
            if (l < r) {
                cs += colSuf[l + 1][r];
                if (cs >= MOD) cs -= MOD;
            }
            colSuf[l][r] = cs;
        }
    }
    printf("%d\n", g[1][n]);
    return 0;
}
