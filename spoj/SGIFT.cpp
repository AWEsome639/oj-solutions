#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> p(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &p[i]);
    sort(p.begin(), p.end());
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + p[i];
    int Q;
    scanf("%d", &Q);
    string out;
    char buf[64];
    while (Q--) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        if (a > b) swap(a, b);
        int l = (int)(lower_bound(p.begin(), p.end(), a) - p.begin());
        int r = (int)(upper_bound(p.begin(), p.end(), b) - p.begin());
        long long ans = pref[r] - pref[l];
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
