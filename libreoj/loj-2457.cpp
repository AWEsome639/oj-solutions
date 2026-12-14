#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k, m;
    scanf("%d %lld %lld", &n, &k, &m);
    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &p[i]);

    vector<int> nxt(n + 1);
    for (int i = 1; i <= n; i++) {
        long long lo = 0, hi = p[n] - p[1];
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            int L = lower_bound(p.begin() + 1, p.end(), p[i] - mid) - p.begin();
            int R = upper_bound(p.begin() + 1, p.end(), p[i] + mid) - p.begin() - 1;
            int cnt = (R - L + 1) - 1;
            if (cnt >= k) hi = mid; else lo = mid + 1;
        }
        long long d = lo;
        int best = n + 1;
        for (int j = i - 1; j >= 1 && p[i] - p[j] <= d; j--)
            if (p[i] - p[j] == d) best = min(best, j);
        for (int j = i + 1; j <= n && p[j] - p[i] <= d; j++)
            if (p[j] - p[i] == d) best = min(best, j);
        nxt[i] = best;
    }

    int LOG = 61;
    vector<vector<int>> up(LOG, vector<int>(n + 1));
    for (int i = 1; i <= n; i++) up[0][i] = nxt[i];
    for (int t = 1; t < LOG; t++)
        for (int i = 1; i <= n; i++)
            up[t][i] = up[t - 1][up[t - 1][i]];

    for (int s = 1; s <= n; s++) {
        long long left = m;
        int cur = s;
        for (int t = LOG - 1; t >= 0; t--) {
            if (left >= (1LL << t)) {
                cur = up[t][cur];
                left -= (1LL << t);
            }
        }
        printf("%d%c", cur, s == n ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log n log P + n log m), Memory: O(n log m)
