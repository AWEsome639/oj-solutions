#include <bits/stdc++.h>
using namespace std;

int main() {
    long long N;
    int caseNo = 0;
    while (scanf("%lld", &N) == 1) {
        long long ans = 0;
        for (long long a = 1; a * a * a <= N; ++a) {
            long long maxb = (long long)sqrt((double)N / (double)a);
            while ((maxb + 1) * (maxb + 1) * a <= N) ++maxb;
            while (maxb * maxb * a > N) --maxb;
            for (long long b = a; b <= maxb; ++b) {
                long long M = N / (a * b);
                if (M < b) continue;
                if (a == b) {
                    if (M == b) ans += 1;
                    else ans += 1 + 3 * (M - b);
                } else {
                    if (M == b) ans += 3;
                    else ans += 3 + 6 * (M - b);
                }
            }
        }
        printf("Case %d: %lld\n", ++caseNo, ans);
    }
    return 0;
}
