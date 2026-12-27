#include <bits/stdc++.h>
using namespace std;
const int MOD = 10007;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> l(n + 1);
    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; ++i) { scanf("%d", &l[i]); pref[i] = pref[i-1] + l[i]; }

    // Part 1: minimal possible largest segment length with at most m cuts
    long long lo = 0, hi = pref[n];
    for (int i = 1; i <= n; ++i) lo = max(lo, (long long)l[i]);
    long long L = hi;
    while (lo <= hi) {
        long long mid = (lo + hi) >> 1;
        int cnt = 1; long long cur = 0;
        for (int i = 1; i <= n; ++i) {
            if (cur + l[i] > mid) { ++cnt; cur = l[i]; }
            else cur += l[i];
        }
        if (cnt <= m + 1) { L = mid; hi = mid - 1; }
        else lo = mid + 1;
    }

    // Part 2: count partitions into <= m+1 contiguous segments each sum <= L, mod 10007
    vector<int> dp_prev(n + 1, 0), dp_cur(n + 1, 0), ps(n + 1, 0);
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (pref[i] <= L) dp_prev[i] = 1; else break;
    }
    ans = dp_prev[n];
    for (int k = 2; k <= m + 1; ++k) {
        ps[0] = 0;
        for (int i = 1; i <= n; ++i) ps[i] = (ps[i-1] + dp_prev[i]) % MOD;
        fill(dp_cur.begin(), dp_cur.end(), 0);
        int j = 0;
        for (int i = 1; i <= n; ++i) {
            while (j < i && pref[i] - pref[j] > L) ++j;
            if (j < i) {
                int sum = ps[i-1] - (j > 0 ? ps[j-1] : 0);
                sum %= MOD; if (sum < 0) sum += MOD;
                dp_cur[i] = sum;
            }
        }
        ans = (ans + dp_cur[n]) % MOD;
        dp_prev.swap(dp_cur);
    }
    printf("%lld %d\n", L, ans);
    return 0;
}
