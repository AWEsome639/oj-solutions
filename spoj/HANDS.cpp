#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int h1, m1, h2, m2;
        scanf("%d:%d", &h1, &m1);
        scanf("%d:%d", &h2, &m2);
        long long s = h1 * 60LL + m1;
        long long e = h2 * 60LL + m2;
        long long kmin = (11LL * s) / 720 + 1; // strictly after start
        long long kmax = (11LL * e) / 720;     // at or before end
        long long ans = (kmax >= kmin) ? (kmax - kmin + 1) : 0;
        printf("%lld\n", ans);
    }
    return 0;
}
