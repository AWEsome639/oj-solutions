#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> w(n);
    for (int i = 0; i < n; i++) {
        char buf[64];
        scanf("%s", buf);
        w[i] = buf;
    }
    sort(w.begin(), w.end());
    // count pairs i<j with rev(w[j]) < rev(w[i]) : inversions of reversed order
    vector<string> r(n);
    for (int i = 0; i < n; i++) { r[i] = w[i]; reverse(r[i].begin(), r[i].end()); }
    vector<string> srt = r;
    sort(srt.begin(), srt.end());
    srt.erase(unique(srt.begin(), srt.end()), srt.end());
    int m = (int)srt.size();
    vector<int> bit(m + 1, 0);
    auto upd = [&](int i) { for (i++; i <= m; i += i & -i) bit[i]++; };
    auto qry = [&](int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    long long ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        int p = (int)(lower_bound(srt.begin(), srt.end(), r[i]) - srt.begin());
        ans += qry(p);          // already inserted items strictly smaller than r[i]
        upd(p);
    }
    printf("%lld\n", ans);
    return 0;
}
