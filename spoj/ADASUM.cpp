#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    static char s[2000005];
    if (scanf("%s", s) != 1) return 0;
    long long endSum = 0, total = 0;
    for (int i = 0; s[i]; ++i) {
        int d = s[i] - '0';
        endSum = (endSum * 10 + (long long)d * (i + 1)) % MOD;
        total += endSum;
        if (total >= MOD) total -= MOD;
    }
    printf("%lld\n", total % MOD);
    return 0;
}
