// LOJ #2044 「CQOI2016」手机号码：数位 DP
// 条件：11 位数，至少 3 个相邻相同数字；不能同时出现 8 和 4
#include <cstdio>
#include <cstring>
using namespace std;

static int dig[11];
static long long memo[11][11][4][2][2][2];
static bool vis[11][11][4][2][2][2];

static long long dfs(int pos, int last, int run, int three, int h4, int h8, int tight) {
    if (pos == 11) return (three && !(h4 && h8)) ? 1 : 0;
    if (!tight && vis[pos][last][run][three][h4][h8]) return memo[pos][last][run][three][h4][h8];
    int lim = tight ? dig[pos] : 9;
    long long total = 0;
    int start = (pos == 0) ? 1 : 0;
    for (int d = start; d <= lim; d++) {
        int nr, nthree;
        if (d == last && last != 10) {
            nr = run < 3 ? run + 1 : 3;
            nthree = three || nr >= 3;
        } else {
            nr = 1;
            nthree = three;
        }
        total += dfs(pos + 1, d, nr, nthree, h4 || (d == 4), h8 || (d == 8), tight && (d == lim));
    }
    if (!tight) { vis[pos][last][run][three][h4][h8] = true; memo[pos][last][run][three][h4][h8] = total; }
    return total;
}

static long long solve(long long x) {
    if (x < 10000000000LL) return 0;
    char buf[16];
    for (int i = 10; i >= 0; i--) { buf[i] = (char)('0' + x % 10); x /= 10; }
    buf[11] = 0;
    for (int i = 0; i < 11; i++) dig[i] = buf[i] - '0';
    memset(vis, 0, sizeof(vis));
    return dfs(0, 10, 0, 0, 0, 0, 1);
}

int main() {
    long long L, R;
    if (scanf("%lld %lld", &L, &R) != 2) return 0;
    printf("%lld\n", solve(R) - solve(L - 1));
    return 0;
}
