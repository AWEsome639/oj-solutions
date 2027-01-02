#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; long long S;
    if (scanf("%d %lld", &n, &S) != 2) return 0;
    vector<long long> pre(n + 1, 0);
    for (int i = 0; i < n; i++) { long long a; scanf("%lld", &a); pre[i + 1] = pre[i] + a; }
    vector<long long> g(n + 1, 0);
    long long ans = 0;
    for (int p = n - 1; p >= 0; p--) {
        long long lim = pre[p] + S;
        int q = (int)(upper_bound(pre.begin(), pre.end(), lim) - pre.begin()) - 1;
        if (q <= p) q = p + 1; // a_i <= S guarantees at least one element
        g[p] = (long long)(n - p) + (q < n ? g[q] : 0);
        ans += g[p];
    }
    printf("%lld\n", ans);
    return 0;
}
