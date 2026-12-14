#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);

    // coordinate compression: values can be up to 1000000
    vector<int> v(a);
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int i = 0; i < n; i++)
        a[i] = int(lower_bound(v.begin(), v.end(), a[i]) - v.begin()) + 1;

    // suffix array by doubling
    vector<int> sa(n), rk(n), tmp(n);
    for (int i = 0; i < n; i++) {
        sa[i] = i;
        rk[i] = a[i];
    }
    for (int len = 1; len < n; len <<= 1) {
        auto cmp = [&](int x, int y) {
            if (rk[x] != rk[y]) return rk[x] < rk[y];
            int rx = (x + len < n) ? rk[x + len] : -1;
            int ry = (y + len < n) ? rk[y + len] : -1;
            return rx < ry;
        };
        sort(sa.begin(), sa.end(), cmp);
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++)
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        rk = tmp;
        if (rk[sa[n - 1]] == n - 1) break; // all ranks distinct already
    }

    // Kasai: lcp[i] = LCP(sa[i-1], sa[i]), lcp[0] unused
    vector<int> pos(n), lcp(n, 0);
    for (int i = 0; i < n; i++) pos[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; i++) {
        if (pos[i] > 0) {
            int j = sa[pos[i] - 1];
            while (i + h < n && j + h < n && a[i + h] == a[j + h]) h++;
            lcp[pos[i]] = h;
            if (h) h--;
        } else {
            h = 0;
        }
    }

    // answer = max over all windows of (k-1) consecutive lcp values of their minimum
    int m = k - 1;
    int ans = 0;
    deque<int> dq; // indices, lcp values increasing
    for (int i = 1; i < n; i++) {
        while (!dq.empty() && lcp[dq.back()] >= lcp[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - m) dq.pop_front();
        if (i >= m) ans = max(ans, lcp[dq.front()]);
    }

    printf("%d\n", ans);
    return 0;
}
