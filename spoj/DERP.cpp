#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    while (scanf("%d", &N) == 1 && N != 0) {
        long long mx[8], mn[8];
        for (int m = 0; m < 8; ++m) { mx[m] = LLONG_MIN; mn[m] = LLONG_MAX; }
        for (int i = 0; i < N; ++i) {
            long long l, x, y;
            scanf("%lld %lld %lld", &l, &x, &y);
            for (int m = 0; m < 8; ++m) {
                long long val = ((m & 1) ? l : -l) + ((m & 2) ? x : -x) + ((m & 4) ? y : -y);
                if (val > mx[m]) mx[m] = val;
                if (val < mn[m]) mn[m] = val;
            }
        }
        long long ans = 0;
        for (int m = 0; m < 8; ++m) ans = max(ans, mx[m] - mn[m]);
        printf("%lld\n", ans);
    }
    return 0;
}
