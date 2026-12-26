#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    while (scanf("%d %d", &N, &M) == 2) {
        vector<int> a(N);
        for (int i = 0; i < N; i++) scanf("%d", &a[i]);
        vector<int> t(2 * N, INT_MIN);
        for (int i = 0; i < N; i++) t[N + i] = a[i];
        for (int i = N - 1; i > 0; i--) t[i] = max(t[i << 1], t[i << 1 | 1]);
        auto rangeMax = [&](int l, int r) { // 0-indexed inclusive
            int res = INT_MIN;
            l += N; r += N + 1;
            while (l < r) {
                if (l & 1) res = max(res, t[l++]);
                if (r & 1) res = max(res, t[--r]);
                l >>= 1; r >>= 1;
            }
            return res;
        };
        int cnt = 0;
        for (int i = 0; i < M; i++) {
            int A, B;
            scanf("%d %d", &A, &B);
            --A; --B;
            int lo = min(A, B), hi = max(A, B);
            // between them: lo+1 .. hi-1 (0-indexed)
            if (lo + 1 > hi - 1) { cnt++; continue; }
            int mx = rangeMax(lo + 1, hi - 1);
            if (mx <= a[A]) cnt++;
        }
        printf("%d\n", cnt);
    }
    return 0;
}
