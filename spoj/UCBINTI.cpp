#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<int> cntOdd(k, 0), cntEven(k, 0);
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        int r = i % k;
        if (x & 1LL) ++cntOdd[r];
        else ++cntEven[r];
    }
    const long long INF = (1LL << 60);
    long long dp0 = 0, dp1 = INF;
    for (int r = 0; r < k; ++r) {
        long long costEven = cntOdd[r];   // make all elements in this residue class even
        long long costOdd = cntEven[r];   // make all odd
        long long ndp0 = min(dp0 + costEven, dp1 + costOdd);
        long long ndp1 = min(dp1 + costEven, dp0 + costOdd);
        dp0 = ndp0; dp1 = ndp1;
    }
    printf("%lld\n", dp0);
    return 0;
}
