#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> L(n), R(n);
    int maxR = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &L[i], &R[i]);
        if (R[i] > maxR) maxR = R[i];
    }
    sort(L.begin(), L.end());
    sort(R.begin(), R.end());

    // breakpoints: t where #{L<t} or #{R<t} changes  ->  L+1, R+1
    vector<int> pts;
    pts.reserve(2 * n + 1);
    for (int i = 0; i < n; i++) {
        pts.push_back(L[i] + 1);
        pts.push_back(R[i] + 1);
    }
    pts.push_back(1);
    pts.push_back(maxR + 1);
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());

    long long ans = 0;
    for (size_t i = 0; i < pts.size(); i++) {
        long long p = pts[i];
        if (p < 1) continue;
        if (p > (long long)maxR + 1) break;
        long long q = (i + 1 < pts.size()) ? (long long)pts[i + 1] : (long long)maxR + 2;
        long long len = q - p;
        if (len <= 0) continue;
        long long a = lower_bound(R.begin(), R.end(), (int)p) - R.begin();       // #{R < p}
        long long k = lower_bound(L.begin(), L.end(), (int)p) - L.begin();       // #{L < p}
        long long f1 = a * ((long long)n - a);
        long long f2 = k * ((long long)n - k);
        ans += min(f1, f2) * len;
    }
    printf("%lld\n", ans);
    return 0;
}
