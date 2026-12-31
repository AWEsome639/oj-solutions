#include <cstdio>
#include <cstring>

static long long memo[10][200];
static char vis[10][200];
static int dig[10];

static long long dfs(int pos, int diff, int tight) {
    if (pos == 9) return diff > 0 ? 1 : 0;
    if (!tight && vis[pos][diff + 90]) return memo[pos][diff + 90];
    int hi = tight ? dig[pos] : 9;
    long long r = 0;
    for (int d = 0; d <= hi; d++) {
        int nd = diff + ((d % 2 == 0) ? d : -d);
        r += dfs(pos + 1, nd, tight && (d == hi));
    }
    if (!tight) { vis[pos][diff + 90] = 1; memo[pos][diff + 90] = r; }
    return r;
}

static long long countUpTo(long long n) {
    if (n < 0) return 0;
    for (int i = 8; i >= 0; i--) { dig[i] = (int)(n % 10); n /= 10; }
    return dfs(0, 0, 1);
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    char out[4096]; int op = 0;
    for (int i = 0; i < t; i++) {
        long long a, b;
        if (scanf("%lld %lld", &a, &b) != 2) break;
        long long ans = countUpTo(b) - countUpTo(a - 1);
        char tmp[32]; int tp = 0;
        long long v = ans;
        if (v == 0) tmp[tp++] = '0';
        while (v > 0) { tmp[tp++] = (char)('0' + (int)(v % 10)); v /= 10; }
        while (tp) out[op++] = tmp[--tp];
        out[op++] = '\n';
    }
    fwrite(out, 1, (size_t)op, stdout);
    return 0;
}
