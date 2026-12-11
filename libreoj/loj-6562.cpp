// dp[i] = best value of a valid plan whose first chosen box is i (weights 1, k, k^2, ...)
#include <cstdio>
#include <cmath>
#include <cstdlib>

static const int MAXN = 100005;
static long long val[MAXN];
static long double dp[MAXN];
static int dq[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    char ks[64];
    scanf("%s", ks);
    long double k = 0;
    {
        long double base = 0.1L;
        bool dot = false;
        for (const char *p = ks; *p; ++p) {
            if (*p == '.') { dot = true; continue; }
            if (!dot) k = k * 10 + (*p - '0');
            else { k += (*p - '0') * base; base *= 0.1L; }
        }
    }
    for (int i = 1; i <= n; ++i) scanf("%lld", &val[i]);

    int head = 0, tail = 0;      /* indices in a non-increasing queue of dp */
    long double best = 0;
    for (int i = n; i >= 1; --i) {
        while (head < tail && dq[head] > i + m) ++head;
        long double w = (head < tail) ? dp[dq[head]] : 0;
        if (i >= n - m + 1) { if (w < 0) w = 0; }   /* allowed to stop here */
        dp[i] = (long double)val[i] + k * w;
        while (head < tail && dp[dq[tail - 1]] <= dp[i]) --tail;
        dq[tail++] = i;
    }
    bool first = true;
    for (int i = 1; i <= m && i <= n; ++i) {
        if (first || dp[i] > best) { best = dp[i]; first = false; }
    }
    if (best > -0.0005L && best < 0.0005L) best = 0;
    printf("%.2Lf\n", best);
    return 0;
}
