#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

static ull Cbin[33][33];

static void initComb() {
    for (int i = 0; i <= 32; i++) {
        Cbin[i][0] = Cbin[i][i] = 1;
        for (int j = 1; j < i; j++) Cbin[i][j] = Cbin[i - 1][j - 1] + Cbin[i - 1][j];
    }
}

// count numbers x in [0, X] (X as 32-bit unsigned value) with popcount == c
static ull countPop(ull X, int c) {
    if (c < 0 || c > 32) return 0;
    ull res = 0;
    int used = 0;
    for (int b = 31; b >= 0; b--) {
        if ((X >> b) & 1ULL) {
            int rem = b; // lower b bits free
            if (c - used >= 0 && c - used <= rem) res += Cbin[rem][c - used];
            used++;
            if (used > c) break;
        }
    }
    if (used == c) res++;
    return res;
}

struct Interval { ull lo, hi; };

int main() {
    initComb();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long m, n, kk;
        scanf("%lld %lld %lld", &m, &n, &kk);
        ull k = (ull)kk;
        const ull LIM = 1ULL << 32;
        vector<Interval> ints;
        if (m >= 0) {
            ints.push_back({(ull)m, (ull)n});
        } else if (n < 0) {
            ints.push_back({(ull)(m + (ll)LIM), (ull)(n + (ll)LIM)});
        } else {
            // m < 0, n == 0
            ints.push_back({0, 0});
            ints.push_back({(ull)(m + (ll)LIM), LIM - 1});
        }
        auto countPrefixPop = [&](ull X, int c) -> ull {
            ull res = 0;
            for (size_t i = 0; i < ints.size(); i++) {
                if (ints[i].lo > X) continue;
                ull hi = min(ints[i].hi, X);
                res += countPop(hi, c);
                if (ints[i].lo > 0) res -= countPop(ints[i].lo - 1, c);
            }
            return res;
        };
        // find popcount group
        int chosen = -1;
        for (int c = 0; c <= 32; c++) {
            ull cnt = countPrefixPop(LIM - 1, c);
            if (k > cnt) k -= cnt;
            else { chosen = c; break; }
        }
        // binary search k-th smallest unsigned value with popcount == chosen
        ull lo = 0, hi = LIM - 1;
        while (lo < hi) {
            ull mid = lo + ((hi - lo) >> 1);
            if (countPrefixPop(mid, chosen) >= k) hi = mid;
            else lo = mid + 1;
        }
        ull ans = lo;
        ll signedAns;
        if (m < 0) {
            if (ans == 0) signedAns = 0;
            else signedAns = (ll)ans - (ll)LIM;
        } else {
            signedAns = (ll)ans;
        }
        printf("%lld\n", signedAns);
    }
    return 0;
}
