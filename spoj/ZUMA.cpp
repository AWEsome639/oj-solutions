#include <bits/stdc++.h>
using namespace std;

int N, K;
int a[105];
int memo[105][105][6];

/*
 solve(l, r, extra): minimum number of marbles to insert so that
 segment [l, r] can be fully vanished, given that 'extra' marbles
 of color a[l] are already attached right before position l.
*/
int solve(int l, int r, int extra) {
    if (l > r) return 0;
    if (l == r) {
        int need = K - 1 - extra;
        return need > 0 ? need : 0;
    }
    int &res = memo[l][r][extra];
    if (res != -1) return res;

    int need = K - 1 - extra;
    if (need < 0) need = 0;

    /* Option 1: top up the left group alone, then clear the remaining part. */
    res = need + solve(l + 1, r, 0);

    /* Option 2: clear the middle, then a[l] merges with a same-colored a[m]. */
    for (int m = l + 1; m <= r; ++m) {
        if (a[m] == a[l]) {
            int ne = extra + 1;
            if (ne > K - 1) ne = K - 1;
            int cand = solve(l + 1, m - 1, 0) + solve(m, r, ne);
            if (cand < res) res = cand;
        }
    }
    return res;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
    memset(memo, -1, sizeof(memo));
    printf("%d\n", solve(0, N - 1, 0));
    return 0;
}
