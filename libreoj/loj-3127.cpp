#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll C[105][105];
static ll cur[105][105], nxt[105][105];
int main() {
    int N, M, A, B;
    ll K;
    if (scanf("%d %d %d %d %lld", &N, &M, &A, &B, &K) != 5) return 0;
    --A; --B;
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) scanf("%lld", &C[i][j]);
    ll pairs = K / 2;
    static ll mxNbr[105][105];
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
        ll mx = -1;
        if (i > 0) mx = max(mx, C[i - 1][j]);
        if (i + 1 < N) mx = max(mx, C[i + 1][j]);
        if (j > 0) mx = max(mx, C[i][j - 1]);
        if (j + 1 < M) mx = max(mx, C[i][j + 1]);
        mxNbr[i][j] = mx;
    }
    const ll NEG = -(1LL << 60);
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) cur[i][j] = NEG;
    cur[A][B] = 0;
    ll ans = 0;
    ll limit = min(pairs, (ll)N * M - 1);
    for (ll step = 1; step <= limit; step++) {
        ll rem = pairs - step;
        for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) {
            ll best = NEG;
            if (i > 0 && cur[i - 1][j] > NEG / 2) best = max(best, cur[i - 1][j] + C[i - 1][j]);
            if (i + 1 < N && cur[i + 1][j] > NEG / 2) best = max(best, cur[i + 1][j] + C[i + 1][j]);
            if (j > 0 && cur[i][j - 1] > NEG / 2) best = max(best, cur[i][j - 1] + C[i][j - 1]);
            if (j + 1 < M && cur[i][j + 1] > NEG / 2) best = max(best, cur[i][j + 1] + C[i][j + 1]);
            if (best <= NEG / 2) { nxt[i][j] = NEG; continue; }
            ll val = best + C[i][j];
            nxt[i][j] = val;
            ll cand = val + rem * (C[i][j] + mxNbr[i][j]);
            if (cand > ans) ans = cand;
        }
        for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) cur[i][j] = nxt[i][j];
    }
    printf("%lld\n", ans);
    return 0;
}
