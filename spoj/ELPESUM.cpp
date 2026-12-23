#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int cs = 1; cs <= T; ++cs) {
        int n;
        scanf("%d", &n);
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());
        long long ans = 0;
        if (n % 2 == 0) {
            int m = n / 2;
            for (int i = m + 1; i <= n - 1; ++i) ans += 2 * a[i];
            for (int i = 0; i <= m - 2; ++i) ans -= 2 * a[i];
            ans += a[m] - a[m - 1];
        } else {
            int m = n / 2;
            long long ans1 = 0, ans2 = 0;
            for (int i = m + 1; i <= n - 1; ++i) ans1 += 2 * a[i];
            for (int i = 0; i <= m - 2; ++i) ans1 -= 2 * a[i];
            ans1 -= a[m - 1] + a[m];
            for (int i = m + 2; i <= n - 1; ++i) ans2 += 2 * a[i];
            for (int i = 0; i <= m - 1; ++i) ans2 -= 2 * a[i];
            ans2 += a[m] + a[m + 1];
            ans = max(ans1, ans2);
        }
        out += "Case " + to_string(cs) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
