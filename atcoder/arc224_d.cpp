#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N; long long K;
        scanf("%d %lld", &N, &K);
        const int D = 7;
        vector<long long> cnt(D + 2, 0);
        for (int d = 1; d <= D; d++) {
            long long lo = 1; for (int t = 1; t < d; t++) lo *= 10;
            long long hi = lo * 10 - 1;
            if (hi > K) hi = K;
            cnt[d] = (hi >= lo) ? hi - lo + 1 : 0;
        }
        auto cap = [&](long long need) -> bool {
            if (N >= 20) return true;
            long long lim = (1LL << N) - 1;
            return need <= lim;
        };
        auto cost = [&](vector<long long> c) -> long long {
            long long left = 0;
            for (int d = 1; d <= D; d++) left += c[d];
            int ptr = D;
            long long res = 0, W = 1, cw = N;
            while (left > 0 && W <= N) {
                long long take = min(cw, left);
                while (take > 0 && ptr >= 1) {
                    long long t = min(take, c[ptr]);
                    res += (long long)ptr * W * t;
                    c[ptr] -= t; take -= t; left -= t;
                    if (c[ptr] == 0) ptr--;
                }
                if (ptr < 1) break;
                W++;
                if (W <= N) {
                    cw = cw * (N - W + 1) / W;
                    if (cw > 2000000LL) cw = 2000000LL;
                }
            }
            return res;
        };
        long long best = -1;
        long long tot = 0;
        for (int d = 1; d <= D; d++) tot += cnt[d];
        if (cap(tot)) best = cost(cnt);
        for (int d = 1; d <= D; d++) {
            if (cnt[d] == 0) continue;
            vector<long long> c = cnt;
            c[d] -= 1;
            long long need = tot - 1;
            if (!cap(need)) continue;
            long long v = cost(c);
            if (best < 0 || v < best) best = v;
        }
        printf("%lld\n", best);
    }
    return 0;
}
