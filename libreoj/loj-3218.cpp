#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<long long> l(n), a(n), b(n);
        long long sa = 0, sb = 0;
        long long minA = LLONG_MAX, maxA = LLONG_MIN;
        for (int i = 0; i < n; i++) {
            scanf("%lld%lld%lld", &l[i], &a[i], &b[i]);
            sa += l[i] * a[i];
            sb += l[i] * b[i];
            minA = min(minA, a[i]);
            maxA = max(maxA, a[i]);
        }
        bool ok = (sa == sb);
        if (ok) {
            for (int i = 0; i < n; i++) {
                if (b[i] < minA || b[i] > maxA) { ok = false; break; }
            }
        }
        puts(ok ? "TAK" : "NIE");
    }
    return 0;
}
// Time: O(n), Memory: O(n)
