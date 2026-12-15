// P3435 OKR-Periods of Words
// For every prefix, its longest period length is (length - shortest non-empty border).
// Sum those lengths over all prefixes. KMP fail chain + path compression, O(k).
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1000005;
static int failArr[MAXN];
static char s[MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (scanf("%s", s + 1) != 1) return 0;

    // Standard prefix function (fail array), 1-indexed.
    failArr[1] = 0;
    for (int i = 2; i <= n; ++i) {
        int j = failArr[i - 1];
        while (j > 0 && s[j + 1] != s[i]) j = failArr[j];
        if (s[j + 1] == s[i]) ++j;
        failArr[i] = j;
    }

    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        // Walk down the fail chain to the shortest non-empty border.
        int j = failArr[i];
        while (failArr[j] > 0) j = failArr[j];
        // Path compression: remember the chain root so later queries are O(1).
        if (failArr[i] > 0) failArr[i] = j;
        // Only prefixes with a non-empty border have a period.
        if (j > 0) ans += (long long)(i - j);
    }

    printf("%lld\n", ans);
    return 0;
}
