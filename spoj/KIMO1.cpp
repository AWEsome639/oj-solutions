#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long M;
        int N;
        scanf("%lld %d", &M, &N);
        vector<long long> a(N);
        for (auto &v : a) scanf("%lld", &v);
        sort(a.begin(), a.end());
        // M == 1: residues all 0, |0-0| != 1 always -> impossible (N >= 2)
        if (M == 1) {
            puts("-1");
            continue;
        }
        long long total = 0;
        bool ok = true;
        for (int i = 1; i < N && ok; i++) {
            long long x = a[i - 1], y = a[i];
            long long D = y - x;            // must be split into D-boosting jumps
            long long rx = x % M, ry = y % M;
            long long delta = ry - rx;      // ordinary difference, in [-(M-1), M-1]
            long long k;
            if (delta == 0) {
                // two jumps needed: one up (+1) and one down (-1), each covering a whole M
                if (D % M != 0) { ok = false; break; }
                k = 1;                       // one inserted number (t = 2 jumps)
            } else if (delta > 0) {
                // all delta jumps go up; each may ride extra full periods
                if (D < delta || (D - delta) % M != 0) { ok = false; break; }
                k = delta - 1;
            } else {
                long long d = -delta;
                // all d jumps go down; each down jump costs M-1 plus whole periods
                if ((D + d) % M != 0) { ok = false; break; }
                long long A = (D + d) / M;
                if (A < d) { ok = false; break; }
                k = d - 1;
            }
            if (k > D - 1) { ok = false; break; }
            total += k;
        }
        printf("%lld\n", ok ? total : -1LL);
    }
    return 0;
}
