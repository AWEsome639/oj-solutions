#include <bits/stdc++.h>
using namespace std;
struct BIT {
    int n; vector<long long> t;
    BIT(int n) : n(n), t(n + 2, 0) {}
    void add(int i, long long v) { for (++i; i <= n; i += i & -i) t[i] += v; }
    void rangeAdd(int l, int r, long long v) { if (l > r) return; add(l, v); add(r + 1, -v); }
    long long point(int i) { long long s = 0; for (++i; i > 0; i -= i & -i) s += t[i]; return s; }
};
int main() {
    int N, M; scanf("%d %d", &N, &M);
    vector<long long> A(N);
    for (auto &x : A) scanf("%lld", &x);
    BIT bit(N);
    for (int i = 0; i < N; i++) bit.rangeAdd(i, i, A[i]);
    for (int k = 0; k < M; k++) {
        long long b; scanf("%lld", &b); int B = (int)b;
        long long cnt = bit.point(B);
        bit.rangeAdd(B, B, -cnt);
        bit.rangeAdd(0, N - 1, cnt / N);
        long long r = cnt % N;
        if (r > 0) {
            int st = (B + 1) % N;
            int end = st + (int)r - 1;
            if (end < N) bit.rangeAdd(st, end, 1);
            else { bit.rangeAdd(st, N - 1, 1); bit.rangeAdd(0, end - N, 1); }
        }
    }
    for (int i = 0; i < N; i++) printf("%lld%c", bit.point(i), i + 1 == N ? '\n' : ' ');
    return 0;
}
