#include <bits/stdc++.h>
using namespace std;

static const short INF = 30000;
static short dp[2005][2005];
static int n, P, Q, Lmax;
static long long pos[2005];

int main() {
    if (!(cin >> n >> P >> Q)) return 0;
    for (int i = 0; i < n; i++) cin >> pos[i];
    sort(pos, pos + n);
    n = (int)(unique(pos, pos + n) - pos);
    if (P > n) P = n;
    if (Q > n) Q = n;
    Lmax = min(Q, n);

    long long lo = 1, hi = 1000000000LL;
    while (lo < hi) {
        long long w = (lo + hi) / 2;
        memset(dp, 0x3f, sizeof(dp));
        dp[0][0] = 0;
        for (int i = 0; i < n; i++) {
            int ns = (int)(upper_bound(pos, pos + n, pos[i] + w - 1) - pos);
            int nl = (int)(upper_bound(pos, pos + n, pos[i] + 2 * w - 1) - pos);
            int up = min(i, Lmax);
            for (int l = 0; l <= up; l++) {
                short cur = dp[i][l];
                if (cur > P) continue;
                if (cur + 1 <= P && dp[ns][l] > cur + 1) dp[ns][l] = (short)(cur + 1);
                if (l + 1 <= Lmax && dp[nl][l + 1] > cur) dp[nl][l + 1] = cur;
            }
        }
        bool ok = false;
        for (int l = 0; l <= Lmax; l++)
            if (dp[n][l] <= P) { ok = true; break; }
        if (ok) hi = w; else lo = w + 1;
    }
    cout << lo << "\n";
    return 0;
}
