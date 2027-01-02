#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<long long> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    unordered_map<long long, int> cnt;
    cnt.reserve(1 << 20);
    cnt.max_load_factor(0.7);
    long long p = 0;
    long long ans = 0;
    cnt[0] = 1;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) p += a[i]; else p -= a[i];
        auto it = cnt.find(p);
        if (it != cnt.end()) { ans += it->second; it->second++; }
        else cnt[p] = 1;
    }
    printf("%lld\n", ans);
    return 0;
}
