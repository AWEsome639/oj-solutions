// LOJ 10167 「一本通 5.3 练习 2」不要 62
// 数位 DP：统计 [0, x] 里不含数字 4 且不含连续 "62" 的数的个数；
// 每次询问答案 = f(m) - f(n-1)，读入 0 0 结束。x < 10^7，位数 ≤ 7。
#include <cstdio>
#include <cstring>

static int d[16], len;
static long long memo[16][2];

static long long dfs(int pos, int prev6, int tight) {
    if (pos == len) return 1;
    if (!tight && memo[pos][prev6] >= 0) return memo[pos][prev6];
    int lim = tight ? d[pos] : 9;
    long long r = 0;
    for (int x = 0; x <= lim; x++) {
        if (x == 4) continue;
        if (prev6 && x == 2) continue;
        r += dfs(pos + 1, x == 6, tight && (x == lim));
    }
    if (!tight) memo[pos][prev6] = r;
    return r;
}

static long long count_valid(long long x) {
    if (x < 0) return 0;
    int tmp[16], k = 0;
    if (x == 0) tmp[k++] = 0;
    while (x > 0) { tmp[k++] = (int)(x % 10); x /= 10; }
    for (int i = 0; i < k; i++) d[i] = tmp[k - 1 - i];
    len = k;
    memset(memo, -1, sizeof(memo));
    return dfs(0, 0, 1);
}

int main() {
    long long n, m;
    while (scanf("%lld %lld", &n, &m) == 2) {
        if (n == 0 && m == 0) break;
        printf("%lld\n", count_valid(m) - count_valid(n - 1));
    }
    return 0;
}
