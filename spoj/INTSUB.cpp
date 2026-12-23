#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    vector<long long> pw(2005, 1);
    for (int i = 1; i < (int)pw.size(); ++i) pw[i] = pw[i - 1] * 2 % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        scanf("%d", &n);
        int N = 2 * n;
        long long ans = 0;
        for (int a = 1; a <= N; ++a) {
            int m = N / a - 1; // multiples of a strictly greater than a
            int e1 = N - a;    // number of elements greater than a
            int e2 = e1 - m;   // nonmultiples of a greater than a
            long long term = pw[e1] - pw[e2];
            if (term < 0) term += MOD;
            ans += term;
            if (ans >= MOD) ans -= MOD;
        }
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
