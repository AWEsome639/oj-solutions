#include <cstdio>
#include <cstring>
#include <cassert>
int main() {
    long long n; if (scanf("%lld", &n) != 1) return 1;
    // choose largest m with C(m,3) <= n
    int m = 3;
    while ((long long)(m+1)*m*(m-1)/6 <= n) m++;
    long long r = n - (long long)m*(m-1)*(m-2)/6;
    static bool adj[505][505]; memset(adj, 0, sizeof adj);
    for (int i = 1; i <= m; i++) for (int j = i+1; j <= m; j++) adj[i][j] = true;
    int x = m;
    while (r > 0) {
        int t = m;
        while ((long long)t*(t-1)/2 > r) t--;
        assert(t >= 2);
        x++;
        for (int i = 1; i <= t; i++) adj[i][x] = true;
        r -= (long long)t*(t-1)/2;
    }
    assert(x <= 500);
    printf("%d\n", x);
    for (int i = 1; i <= x-1; i++) {
        for (int j = i+1; j <= x; j++) printf("%d%c", adj[i][j] ? 1 : 0, j == x ? '\n' : ' ');
    }
    return 0;
}
