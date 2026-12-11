// 3505 Count ordered pairs (i,j), i!=j, with a_i dividing a_j
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    const int LIM = 500000;
    static int cnt[LIM + 2];
    int mx = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        ++cnt[x];
        if (x > mx) mx = x;
    }
    long long ans = 0;
    for (int v = 1; v <= mx; ++v) {
        if (!cnt[v]) continue;
        long long multi = 0;
        for (int m = v; m <= mx; m += v) multi += cnt[m];
        ans += multi * cnt[v];
    }
    printf("%lld\n", ans - n);   /* remove the i == j self pairs */
    return 0;
}
