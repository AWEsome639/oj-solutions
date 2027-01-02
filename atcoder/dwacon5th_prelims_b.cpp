#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; long long k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    vector<long long> sums;
    sums.reserve((size_t)n * (n + 1) / 2);
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) { s += a[j]; sums.push_back(s); }
    }
    long long ans = 0;
    for (int b = 45; b >= 0; b--) {
        long long cand = ans | (1LL << b);
        long long cnt = 0;
        for (long long s : sums) if ((s & cand) == cand) cnt++;
        if (cnt >= k) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
