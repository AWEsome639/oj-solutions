#include <bits/stdc++.h>
using namespace std;
int n;
long long x;
vector<long long> a, vals;
vector<int> f, h;
int idx(long long v) {
    return lower_bound(vals.begin(), vals.end(), v) - vals.begin() + 1;
}
struct BIT {
    vector<int> t;
    int n;
    BIT(int n): n(n), t(n+2, 0) {}
    void upd(int i, int v) { for (; i <= n; i += i & -i) t[i] = max(t[i], v); }
    int qry(int i) { int r = 0; for (; i > 0; i -= i & -i) r = max(r, t[i]); return r; }
};
int main() {
    scanf("%d %lld", &n, &x);
    a.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size();
    f.resize(n); h.resize(n);
    BIT bitf(m);
    for (int i = 0; i < n; i++) {
        int p = idx(a[i]);
        f[i] = bitf.qry(p - 1) + 1;
        bitf.upd(p, f[i]);
    }
    // suffix max: reverse index r = m-p+1, query suffix value > a[i] => r < m-p+1
    BIT bith(m);
    for (int i = n - 1; i >= 0; i--) {
        int p = idx(a[i]);
        int r = m - p + 1;
        // values > a[i] have p' > p, reverse r' < r
        h[i] = bith.qry(r - 1) + 1;
        bith.upd(r, h[i]);
    }
    int ans = 1;
    for (int i = 0; i < n; i++) ans = max(ans, f[i]);
    BIT bit(m);
    for (int j = 0; j < n; j++) {
        long long limit = a[j] + x;
        int p = lower_bound(vals.begin(), vals.end(), limit) - vals.begin();
        if (p > 0) {
            int best = bit.qry(p);
            if (best > 0) ans = max(ans, best + h[j]);
        }
        bit.upd(idx(a[j]), f[j]);
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
