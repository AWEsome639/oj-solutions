#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 1005;

int C[MAXN][MAXN];
int pref[MAXN][MAXN];

int rangeSum(int row, int l, int r) {
    if (l < 0) l = 0;
    if (r > row) r = row;
    if (l > r) return 0;
    int res = pref[row][r];
    if (l > 0) {
        res -= pref[row][l - 1];
        if (res < 0) res += MOD;
    }
    return res;
}

int main() {
    int n, a, b, c, d;
    scanf("%d %d %d %d %d", &n, &a, &b, &c, &d);

    C[0][0] = 1;
    pref[0][0] = 1;
    for (int i = 1; i <= n; ++i) {
        C[i][0] = 1;
        pref[i][0] = 1;
        for (int j = 1; j <= i; ++j) {
            long long v = C[i - 1][j - 1];
            if (j <= i - 1) v += C[i - 1][j];
            if (v >= MOD) v -= MOD;
            C[i][j] = (int)v;
            pref[i][j] = pref[i][j - 1] + C[i][j];
            if (pref[i][j] >= MOD) pref[i][j] -= MOD;
        }
    }

    int limit = min(min(a, b), min(c, d));
    limit = min(limit, n / 4);

    long long answer = 0;
    for (int k = 0; k <= limit; ++k) {
        int m = n - 4 * k;
        int na = a - k;
        int nb = b - k;
        int nc = c - k;
        int nd = d - k;

        int low = max(0, m - nc - nd);
        int high = min(m, na + nb);

        long long ways = 0;
        for (int mid = low; mid <= high; ++mid) {
            int left = rangeSum(mid, max(0, mid - nb), min(mid, na));
            int rem = m - mid;
            int right = rangeSum(rem, max(0, rem - nd), min(rem, nc));
            long long cur = (long long)C[m][mid] * left % MOD * right % MOD;
            ways += cur;
            if (ways >= MOD) ways -= MOD;
        }

        ways = ways * C[n - 3 * k][k] % MOD;
        if (k & 1) {
            answer -= ways;
            if (answer < 0) answer += MOD;
        } else {
            answer += ways;
            if (answer >= MOD) answer -= MOD;
        }
    }

    printf("%lld\n", answer);
    return 0;
}
