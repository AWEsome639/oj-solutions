// WAYHOME - The Bridge to Home
// Classic bridge-crossing greedy: at most two people cross together, carry the light.
// For the two slowest remaining people, choose the cheaper of two shuttle strategies.
#include <cstdio>
#include <algorithm>
using namespace std;

int a[1005];

int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    while (C--) {
        int n;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        sort(a, a + n);
        long long ans = 0;
        int m = n;
        while (m > 3) {
            // Strategy 1: fastest person escorts each of the two slowest alone.
            long long s1 = (long long)a[m - 1] + a[0] + a[m - 2] + a[0];
            // Strategy 2: two fastest shuttle; slowest pair crosses together.
            long long s2 = (long long)a[1] + a[0] + a[m - 1] + a[1];
            ans += min(s1, s2);
            m -= 2;
        }
        if (m == 3) ans += (long long)a[2] + a[1] + a[0];
        else if (m == 2) ans += a[1];
        else if (m == 1) ans += a[0];
        printf("%lld\n", ans);
    }
    return 0;
}
