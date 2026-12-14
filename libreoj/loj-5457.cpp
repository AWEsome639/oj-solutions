#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int N;
    ll R, U;
    if (scanf("%d %lld %lld", &N, &R, &U) != 3) return 0;
    if (N <= 1) { printf("0\n"); return 0; }
    vector<ll> G(N + 1, 0);
    G[1] = 0;
    for (int m = 2; m <= N - 1; m++) {
        ll best = U + G[(m + 1) / 2];
        int lim = (m - 1) / 2;
        if (lim >= 1) {
            int lo = 1, hi = lim + 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                ll A = U + G[mid];
                ll B = R + G[m - 2 * mid];
                if (A >= B) hi = mid;
                else lo = mid + 1;
            }
            int p = lo;
            for (int x = p - 1; x <= p; x++) {
                if (x < 1 || x > lim) continue;
                ll A = U + G[x];
                ll B = R + G[m - 2 * x];
                ll cand = A > B ? A : B;
                if (cand < best) best = cand;
            }
        }
        G[m] = best;
    }
    ll ans = LLONG_MAX;
    int lim = (N - 1) / 2;
    if (lim >= 1) {
        int lo = 1, hi = lim + 1;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            ll A = U + G[mid];
            ll B = R + G[N - 2 * mid];
            if (A >= B) hi = mid;
            else lo = mid + 1;
        }
        int p = lo;
        for (int x = p - 1; x <= p; x++) {
            if (x < 1 || x > lim) continue;
            ll A = U + G[x];
            ll B = R + G[N - 2 * x];
            ll cand = A > B ? A : B;
            if (cand < ans) ans = cand;
        }
    }
    if (N % 2 == 0) {
        ll cand = U + G[N / 2];
        if (cand < ans) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
