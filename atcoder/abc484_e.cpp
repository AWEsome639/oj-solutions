#include <bits/stdc++.h>
using namespace std;
// ABC484 E: count subarrays with sum in [L,R]
struct BIT {
    int n; vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, int v) { for (i++; i <= n; i += i & -i) t[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; } // [0,i)
};
int main() {
    int N; long long L, R;
    if (scanf("%d %lld %lld", &N, &L, &R) != 3) return 0;
    vector<long long> pre(N + 1, 0);
    for (int i = 0; i < N; i++) { long long a; scanf("%lld", &a); pre[i + 1] = pre[i] + a; }
    vector<long long> vals(pre.begin(), pre.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    BIT bit(m);
    long long ans = 0;
    for (int j = 1; j <= N; j++) {
        bit.add((int)(lower_bound(vals.begin(), vals.end(), pre[j - 1]) - vals.begin()), 1);
        long long lo = pre[j] - R, hi = pre[j] - L;
        int li = (int)(lower_bound(vals.begin(), vals.end(), lo) - vals.begin());
        int ri = (int)(upper_bound(vals.begin(), vals.end(), hi) - vals.begin());
        if (ri > li) ans += bit.sum(ri) - bit.sum(li);
    }
    printf("%lld\n", ans);
    return 0;
}
