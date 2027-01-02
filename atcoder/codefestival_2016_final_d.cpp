#include <cstdio>
#include <vector>
int cnt[100005];
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 0; i < N; i++) { int x; scanf("%d", &x); cnt[x]++; }
    // group residual classes
    std::vector<long long> tot(M, 0);      // total cards per residue
    std::vector<long long> oddcnt(M, 0);   // number of values with odd count
    for (int v = 1; v <= 100000; v++) {
        if (!cnt[v]) continue;
        int r = v % M;
        tot[r] += cnt[v];
        if (cnt[v] & 1) oddcnt[r]++;
    }
    long long ans = 0;
    std::vector<char> done(M, 0);
    for (int r = 0; r < M; r++) {
        if (done[r]) continue;
        int s = (M - r) % M;
        done[r] = 1; done[s] = 1;
        if (r == s) { ans += tot[r] / 2; continue; }
        long long A = tot[r], B = tot[s], oa = oddcnt[r], ob = oddcnt[s];
        long long lim = A < B ? A : B;
        long long best = 0;
        for (long long k = 0; k <= lim; k++) {
            long long ma = (k <= oa) ? (oa - k) : ((k - oa) & 1);
            long long mb = (k <= ob) ? (ob - k) : ((k - ob) & 1);
            long long pairs = k + (A - k - ma) / 2 + (B - k - mb) / 2;
            if (pairs > best) best = pairs;
        }
        ans += best;
    }
    printf("%lld\n", ans);
    return 0;
}
