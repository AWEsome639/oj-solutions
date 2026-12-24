#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    int tc = 1;
    while (scanf("%d", &n) == 1 && n != 0) {
        vector<array<ll,3>> g(n), res(n);
        for (int i = 0; i < n; ++i)
            scanf("%lld %lld %lld", &g[i][0], &g[i][1], &g[i][2]);
        res[n-1][0] = g[n-1][0] + g[n-1][1];
        res[n-1][1] = g[n-1][1];
        res[n-2][2] = g[n-2][2] + g[n-1][1];
        res[n-2][1] = g[n-2][1] + g[n-1][1] + min(0LL, min(g[n-2][2], g[n-1][0]));
        res[n-2][0] = g[n-2][0] + g[n-1][1] + min(0LL, min(g[n-1][0], min(g[n-2][1], g[n-2][1] + g[n-2][2])));
        for (int i = n - 3; i >= 0; --i) {
            res[i][2] = g[i][2] + min(res[i+1][1], res[i+1][2]);
            res[i][1] = g[i][1] + min(res[i][2], min(res[i+1][0], min(res[i+1][1], res[i+1][2])));
            res[i][0] = g[i][0] + min(res[i][1], min(res[i+1][0], res[i+1][1]));
        }
        printf("%d. %lld\n", tc++, res[0][1]);
    }
    return 0;
}
