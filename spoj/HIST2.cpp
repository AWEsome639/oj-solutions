#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    while (scanf("%d", &N) == 1 && N != 0) {
        vector<int> h(N);
        for (int i = 0; i < N; i++) scanf("%d", &h[i]);
        int full = (1 << N) - 1;
        vector<long long> best((size_t)(full + 1) * N, -1), cnt((size_t)(full + 1) * N, 0);
        for (int i = 0; i < N; i++) {
            best[(size_t)(1 << i) * N + i] = h[i];
            cnt[(size_t)(1 << i) * N + i] = 1;
        }
        for (int mask = 1; mask <= full; mask++) {
            for (int last = 0; last < N; last++) {
                if (!(mask & (1 << last))) continue;
                long long cur = best[(size_t)mask * N + last];
                if (cur < 0) continue;
                long long c = cnt[(size_t)mask * N + last];
                for (int j = 0; j < N; j++) {
                    if (mask & (1 << j)) continue;
                    int nm = mask | (1 << j);
                    long long nv = cur + (long long)abs(h[last] - h[j]);
                    size_t idx = (size_t)nm * N + j;
                    if (nv > best[idx]) {
                        best[idx] = nv;
                        cnt[idx] = c;
                    } else if (nv == best[idx]) {
                        cnt[idx] += c;
                    }
                }
            }
        }
        long long mx = -1, ways = 0;
        for (int last = 0; last < N; last++) {
            long long val = best[(size_t)full * N + last];
            if (val < 0) continue;
            val += h[last];
            long long c = cnt[(size_t)full * N + last];
            if (val > mx) { mx = val; ways = c; }
            else if (val == mx) ways += c;
        }
        printf("%lld %lld\n", 2LL * N + mx, ways);
    }
    return 0;
}
