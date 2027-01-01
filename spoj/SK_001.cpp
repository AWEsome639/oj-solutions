#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<long long> a(n);
        for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
        sort(a.begin(), a.end());

        long long ans = 0;
        long long group = 1;   // k-th distinct score group (ascending), k sweets each
        long long cnt = 0;

        for (int i = 0; i < n; i++) {
            if (i == 0) {
                cnt = 1;
            } else if (a[i] == a[i - 1]) {
                cnt++;
            } else {
                ans = (ans + group * cnt) % MOD;
                group++;
                cnt = 1;
            }
        }
        ans = (ans + group * cnt) % MOD;

        printf("%lld\n", ans);
    }
    return 0;
}
