#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> h(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &h[i]);
    sort(h.begin(), h.end());
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + h[i];
    long long ans = LLONG_MAX;
    for (int i = 0; i < n; ++i) {
        if (i > 0 && h[i] == h[i - 1]) continue;
        long long target = h[i];
        // prefix before first occurrence i (since i is first of value due skip above)
        int pos = i;
        long long cost = pref[pos] + (pref[n] - pref[pos]) - (long long)(n - pos) * target;
        if (cost < ans) ans = cost;
    }
    printf("%lld\n", ans);
    return 0;
}
