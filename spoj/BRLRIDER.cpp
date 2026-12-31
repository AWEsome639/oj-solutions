#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const long double PI = acosl(-1.0L);
    const long double TAU = 2.0L * PI;
    vector<pair<long double,long double> > seg;
    bool full = false;
    for (int i = 0; i < n; i++) {
        int x, y, r;
        if (scanf("%d %d %d", &x, &y, &r) != 3) return 0;
        if (r <= 0) continue;
        long double d = sqrtl((long double)x * x + (long double)y * y);
        if (d < (long double)r) { full = true; continue; }
        long double half = asinl(((long double)r >= d) ? 1.0L : (long double)r / d);
        long double c = atan2l((long double)y, (long double)x);
        long double l = c - half, rr = c + half;
        // normalize into [0, TAU)
        l = fmodl(l, TAU); if (l < 0) l += TAU;
        rr = l + 2.0L * half;
        if (rr <= TAU) seg.push_back(make_pair(l, rr));
        else { seg.push_back(make_pair(l, TAU)); seg.push_back(make_pair(0.0L, rr - TAU)); }
    }
    long double cov = 0.0L;
    if (full) cov = TAU;
    else if (!seg.empty()) {
        sort(seg.begin(), seg.end());
        long double cl = seg[0].first, cr = seg[0].second;
        for (size_t i = 1; i < seg.size(); i++) {
            if (seg[i].first <= cr) { if (seg[i].second > cr) cr = seg[i].second; }
            else { cov += cr - cl; cl = seg[i].first; cr = seg[i].second; }
        }
        cov += cr - cl;
        if (cov > TAU) cov = TAU;
    }
    long double pct = cov / TAU * 100.0L;
    long long ans = (long long)(pct + 0.5L);
    printf("%lld%%\n", ans);
    return 0;
}
