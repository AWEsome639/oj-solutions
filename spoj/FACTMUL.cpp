#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef unsigned __int128 u128;
static const ull MOD = 109546051211ULL;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ull fac = 1, ans = 1;
    for (int i = 1; i <= n; ++i) {
        fac = (ull)((u128)fac * (ull)i % MOD);
        ans = (ull)((u128)ans * fac % MOD);
    }
    printf("%llu\n", ans);
    return 0;
}
