#include <bits/stdc++.h>
using namespace std;

// memo[pos][prev]: count from position pos with previous digit prev,
// only used when the prefix is already smaller than the bound (no tight)
// and a nonzero digit has appeared (started). prev == 10 means "no digit yet".
long long memo[12][12];
int digitsArr[12];
int len;

long long dfs(int pos, int prev, bool tight, bool started) {
    if (pos == len) return started ? 1 : 0;
    if (!tight && started && memo[pos][prev] != -1) return memo[pos][prev];

    long long res = 0;
    int up = tight ? digitsArr[pos] : 9;
    for (int d = 0; d <= up; ++d) {
        bool ntight = tight && (d == up);
        if (!started) {
            // still skipping leading zeros
            if (d == 0) res += dfs(pos + 1, 10, ntight, false);
            else res += dfs(pos + 1, d, ntight, true);
        } else {
            if (abs(d - prev) >= 2) res += dfs(pos + 1, d, ntight, true);
        }
    }

    if (!tight && started) memo[pos][prev] = res;
    return res;
}

// number of windy numbers in [1, x]
long long countWindy(long long x) {
    if (x <= 0) return 0;
    int tmp[12], c = 0;
    while (x > 0) {
        tmp[c++] = (int)(x % 10);
        x /= 10;
    }
    for (int i = 0; i < c; ++i) digitsArr[i] = tmp[c - 1 - i];
    len = c;
    memset(memo, -1, sizeof(memo));
    return dfs(0, 10, true, false);
}

int main() {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;
    printf("%lld\n", countWindy(b) - countWindy(a - 1));
    return 0;
}
