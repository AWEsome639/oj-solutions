#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000003;
const int MAXN = 15;
const int MAXL = 50;

/* dp[0/1][mask]: rolling layer, mask = set of strings still matching */
static int dp[2][1 << MAXN];

int main() {
    int tc;
    if (scanf("%d", &tc) != 1) return 0;
    while (tc--) {
        int n, k;
        scanf("%d %d", &n, &k);
        char s[MAXN][MAXL + 5];
        for (int i = 0; i < n; i++) scanf("%s", s[i]);
        int L = (int)strlen(s[0]);
        int full = 1 << n;

        /* For each position: distinct masks of strings that accept a letter,
           together with how many of the 26 letters produce that mask. */
        vector<vector<int> > masks(L), ways(L);
        for (int i = 0; i < L; i++) {
            for (int c = 0; c < 26; c++) {
                int m = 0;
                for (int j = 0; j < n; j++) {
                    if (s[j][i] == '?' || s[j][i] - 'a' == c) m |= 1 << j;
                }
                int pos = -1;
                for (size_t p = 0; p < masks[i].size(); p++) {
                    if (masks[i][p] == m) { pos = (int)p; break; }
                }
                if (pos < 0) {
                    masks[i].push_back(m);
                    ways[i].push_back(1);
                } else {
                    ways[i][pos]++;
                }
            }
        }

        for (int m = 0; m < full; m++) dp[0][m] = 0;
        dp[0][full - 1] = 1;
        int cur = 0;
        for (int i = 0; i < L; i++) {
            int nxt = cur ^ 1;
            for (int m = 0; m < full; m++) dp[nxt][m] = 0;
            int cnt = (int)masks[i].size();
            for (int m = 0; m < full; m++) {
                int val = dp[cur][m];
                if (val == 0) continue;
                for (int p = 0; p < cnt; p++) {
                    int nm = m & masks[i][p];
                    long long add = (long long)val * ways[i][p] % MOD;
                    int t = dp[nxt][nm] + (int)add;
                    if (t >= MOD) t -= MOD;
                    dp[nxt][nm] = t;
                }
            }
            cur = nxt;
        }

        int ans = 0;
        for (int m = 0; m < full; m++) {
            int val = dp[cur][m];
            if (val == 0) continue;
            int c = 0, t = m;
            while (t) { c += t & 1; t >>= 1; }
            if (c == k) {
                ans += val;
                if (ans >= MOD) ans -= MOD;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
