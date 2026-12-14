#include <bits/stdc++.h>
using namespace std;

struct Mine {
    long long x, d;
};

int main() {
    int n;
    scanf("%d", &n);
    vector<Mine> a(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &a[i].x, &a[i].d);
    sort(a.begin(), a.end(), [](const Mine& p, const Mine& q) {
        return p.x < q.x;
    });
    vector<int> lo(n), hi(n);
    for (int i = 0; i < n; i++) {
        int l = i, r = i;
        bool changed = true;
        while (changed) {
            changed = false;
            long long L = LLONG_MAX, R = LLONG_MIN;
            for (int k = l; k <= r; k++) {
                L = min(L, a[k].x - a[k].d);
                R = max(R, a[k].x + a[k].d);
            }
            while (l > 0 && a[l - 1].x >= L) { l--; changed = true; }
            while (r + 1 < n && a[r + 1].x <= R) { r++; changed = true; }
        }
        lo[i] = l;
        hi[i] = r;
    }
    double ans = 0.0;
    for (int i = 0; i < n; i++) {
        int cnt = 0;
        for (int j = 0; j < n; j++) {
            if (lo[j] <= i && i <= hi[j]) cnt++;
        }
        ans += 1.0 / cnt;
    }
    printf("%.4f\n", ans);
    return 0;
}
// Time: O(n^2), Memory: O(n)
