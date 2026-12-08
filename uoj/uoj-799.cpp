// UOJ 799 - standard IO (no grader), must have main
#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n, m, x;
    if (scanf("%d %d %d", &n, &m, &x) != 3) return 0;
    std::vector<int> L(m), R(m);
    const int INF = 1 << 30;
    // minLeft[L] = min{ l_t : r_t >= L }   (suffix-min over r)
    std::vector<int> minLeft(n + 2, INF);
    // maxRight[R] = max{ r_t : l_t <= R }  (prefix-max over l)
    std::vector<int> maxRight(n + 2, 0);
    for (int i = 0; i < m; i++) {
        int l, r;
        scanf("%d %d", &l, &r);
        L[i] = l; R[i] = r;
        if (l < minLeft[r]) minLeft[r] = l;
        if (r > maxRight[l]) maxRight[l] = r;
    }
    for (int p = n - 1; p >= 1; p--)
        if (minLeft[p + 1] < minLeft[p]) minLeft[p] = minLeft[p + 1];
    for (int p = 2; p <= n; p++)
        if (maxRight[p - 1] > maxRight[p]) maxRight[p] = maxRight[p - 1];

    int lo = x;                        // leftmost reachable station
    while (minLeft[lo] < lo) lo = minLeft[lo];
    int hi = x;                        // rightmost reachable station
    while (maxRight[hi] > hi) hi = maxRight[hi];

    std::vector<int> ans;
    for (int i = 0; i < m; i++) {
        if (R[i] >= lo && L[i] < x) ans.push_back(L[i]);
        if (L[i] <= hi && R[i] > x) ans.push_back(R[i]);
    }
    std::sort(ans.begin(), ans.end());
    ans.erase(std::unique(ans.begin(), ans.end()), ans.end());
    for (size_t i = 0; i < ans.size(); i++) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');
    return 0;
}
