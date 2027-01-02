#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; long long C;
    if (scanf("%d %lld", &N, &C) != 2) return 0;
    vector<long long> x(N + 1), v(N + 1);
    for (int i = 1; i <= N; i++) scanf("%lld %lld", &x[i], &v[i]);
    vector<long long> pre(N + 1, 0), suf(N + 2, 0);
    for (int i = 1; i <= N; i++) pre[i] = pre[i - 1] + v[i];
    for (int i = N; i >= 1; i--) suf[i] = suf[i + 1] + v[i];
    // bestC[i] = max_{j<=i} (pre[j] - x[j])        : walk clockwise to j, stop there
    // bestCC[j] = max_{k>=j} (suf[k] - (C - x[k]))  : walk counterclockwise to k, stop there
    vector<long long> bestC(N + 2, LLONG_MIN / 4), bestCC(N + 2, LLONG_MIN / 4);
    for (int i = 1; i <= N; i++) bestC[i] = max(bestC[i - 1], pre[i] - x[i]);
    for (int j = N; j >= 1; j--) bestCC[j] = max(bestCC[j + 1], suf[j] - (C - x[j]));
    long long ans = 0;
    for (int i = 1; i <= N; i++) {
        // clockwise only
        ans = max(ans, pre[i] - x[i]);
        // counterclockwise only
        ans = max(ans, suf[i] - (C - x[i]));
    }
    for (int i = 1; i <= N; i++) {
        // clockwise to i, back to 0, then counterclockwise to j>i
        if (i + 1 <= N && bestCC[i + 1] > LLONG_MIN / 8) {
            long long val = pre[i] - 2 * x[i] + bestCC[i + 1];
            ans = max(ans, val);
        }
        // counterclockwise to i, back to 0, then clockwise to j<i
        if (i - 1 >= 1 && bestC[i - 1] > LLONG_MIN / 8) {
            long long val = suf[i] - 2 * (C - x[i]) + bestC[i - 1];
            ans = max(ans, val);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
