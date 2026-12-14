#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long n, m;
        scanf("%lld %lld", &n, &m);
        __int128 nm = (__int128)n * m;
        __int128 S = nm * (nm + 1) / 2;

        auto V = [&](long long k) -> __int128 {
            return (__int128)k * m * n * (n - 1) / 2 + (__int128)n * k * (k + 1) / 2;
        };
        auto H = [&](long long k) -> __int128 {
            return (__int128)m * m * k * (k - 1) / 2 + (__int128)k * m * (m + 1) / 2;
        };

        __int128 bestV = -1, bestH = -1;
        long long cutV = 1, cutH = 1;

        if (m >= 2) {
            long long lo = 1, hi = m - 1, k = 1;
            while (lo <= hi) {
                long long mid = (lo + hi) / 2;
                if (V(mid) <= S / 2) { k = mid; lo = mid + 1; }
                else hi = mid - 1;
            }
            for (long long cand = k; cand <= min(k + 1, m - 1); cand++) {
                __int128 obj = max(V(cand), S - V(cand));
                if (bestV == -1 || obj < bestV) { bestV = obj; cutV = cand + 1; }
            }
        }
        if (n >= 2) {
            long long lo = 1, hi = n - 1, k = 1;
            while (lo <= hi) {
                long long mid = (lo + hi) / 2;
                if (H(mid) <= S / 2) { k = mid; lo = mid + 1; }
                else hi = mid - 1;
            }
            for (long long cand = k; cand <= min(k + 1, n - 1); cand++) {
                __int128 obj = max(H(cand), S - H(cand));
                if (bestH == -1 || obj < bestH) { bestH = obj; cutH = cand + 1; }
            }
        }

        if (bestH == -1 || (bestV != -1 && bestV <= bestH))
            printf("V %lld\n", cutV);
        else
            printf("H %lld\n", cutH);
    }
    return 0;
}
// Time: O(t log(min(n,m))), Memory: O(1)
