#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    int caseNo = 0;
    while (scanf("%d %d %d", &n, &m, &k) == 3) {
        vector<long long> h(n);
        for (int i = 0; i < n; i++) scanf("%lld", &h[i]);
        sort(h.begin(), h.end());
        vector<long long> a(m), b(m);
        for (int i = 0; i < m; i++) scanf("%lld %lld", &a[i], &b[i]);
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < m; i++) {
            long long lo = (i == 0 ? 0 : b[i - 1]);
            long long hi = a[i];
            // bridges with lo < h <= hi
            int l = upper_bound(h.begin(), h.end(), lo) - h.begin();
            int r = upper_bound(h.begin(), h.end(), hi) - h.begin();
            if (l < r) { diff[l]++; diff[r]--; }
        }
        int cur = 0, ans = 0;
        for (int i = 0; i < n; i++) {
            cur += diff[i];
            if (cur >= k) ans++;
        }
        printf("Case %d: %d\n", ++caseNo, ans);
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
