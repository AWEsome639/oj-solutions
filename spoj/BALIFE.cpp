#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n != -1) {
        vector<long long> a(n);
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            scanf("%lld", &a[i]);
            sum += a[i];
        }
        if (sum % n != 0) {
            printf("-1\n");
            continue;
        }
        long long avg = sum / n;
        long long pref = 0, ans = 0;
        for (int i = 0; i < n; i++) {
            pref += a[i];
            long long d = pref - avg * (long long)(i + 1);
            if (d < 0) d = -d;
            if (d > ans) ans = d;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
