#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

/* b is the xor prefix sum of a. Known positions of a chain the b values:
   a run of consecutive known positions q..q+L-1 gives
   b_{q+t} = z xor (v_q xor ... xor v_{q+t}) with z = b_{q-1}
   (z is pinned to 0 when q == 1). All other b values may be 0, so the
   runs are independent; choose every bit of z to pay the least. */
int main() {
    long long n;
    int m;
    scanf("%lld %d", &n, &m);
    vector<pair<long long, long long> > a(m);
    for (int i = 0; i < m; ++i) scanf("%lld %lld", &a[i].first, &a[i].second);
    sort(a.begin(), a.end());

    long long total = 0;
    int i = 0;
    while (i < m) {
        int j = i;
        while (j + 1 < m && a[j + 1].first == a[j].first + 1) ++j;
        long long startPos = a[i].first;
        int L = j - i + 1;
        long long bitCnt[31] = {0};
        long long cur = 0;
        for (int t = i; t <= j; ++t) {
            cur ^= a[t].second;
            for (int b = 0; b < 31; ++b)
                if ((cur >> b) & 1LL) ++bitCnt[b];
        }
        bool hasPrev = (startPos > 1);
        for (int b = 0; b < 31; ++b) {
            long long c1 = bitCnt[b];            /* items with this bit set */
            long long c0 = (L - bitCnt[b]);      /* items where that bit is free */
            if (!hasPrev) {
                total += c1 << b;                /* z forced to 0 */
            } else {
                long long cost0 = c1;
                long long cost1 = 1 + c0;        /* b_{q-1} itself pays this bit */
                total += (cost0 < cost1 ? cost0 : cost1) << b;
            }
        }
        i = j + 1;
    }
    printf("%lld\n", total);
    return 0;
}
