#include <bits/stdc++.h>
using namespace std;

static int n, K, m;
static int col[105], cnt[105];
static int memo[105][105][6];

static inline int capof(int c) { return c < K ? c : K; }

static int f(int l, int r, int cap) {
    if (l > r) return 0;
    int &v = memo[l][r][cap];
    if (v >= 0) return v;
    int ncap = (l + 1 <= r) ? capof(cnt[l + 1]) : 0;
    int res = (K - cap) + f(l + 1, r, ncap);
    for (int t = l + 1; t <= r; ++t) {
        if (col[t] != col[l]) continue;
        int c2 = cap + cnt[t];
        if (c2 > K) c2 = K;
        int mcap = (l + 1 <= t - 1) ? capof(cnt[l + 1]) : 0;
        int x = f(l + 1, t - 1, mcap) + f(t, r, c2);
        if (x < res) res = x;
    }
    return v = res;
}

int main() {
    if (scanf("%d %d", &n, &K) != 2) return 0;
    m = 0;
    int prev = -1;
    for (int i = 0; i < n; ++i) {
        int c;
        if (scanf("%d", &c) != 1) break;
        if (m > 0 && c == prev) {
            ++cnt[m - 1];
        } else {
            col[m] = c;
            cnt[m] = 1;
            ++m;
            prev = c;
        }
    }
    if (m == 0) {
        printf("0\n");
        return 0;
    }
    memset(memo, -1, sizeof(memo));
    printf("%d\n", f(0, m - 1, capof(cnt[0])));
    return 0;
}
