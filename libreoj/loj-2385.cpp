#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    vector<pair<long long, long long> > raw(N);
    for (int i = 0; i < N; i++) scanf("%lld %lld", &raw[i].first, &raw[i].second);
    sort(raw.begin(), raw.end(), [](const pair<long long,long long>& a, const pair<long long,long long>& b) {
        if (a.first != b.first) return a.first < b.first;
        return a.second > b.second;
    });
    vector<long long> S(1, 0), T(1, 0);
    long long maxT = -1;
    for (int i = 0; i < N; i++) {
        if (raw[i].second > maxT) {
            S.push_back(raw[i].first);
            T.push_back(raw[i].second);
            maxT = raw[i].second;
        }
    }
    int M = (int)S.size() - 1;
    int D = N - M;

    // All dominated intervals: if we may fire only dominated ones, coverage is full union.
    if (K <= D) {
        long long ans = 0;
        for (int i = 1; i <= M; i++) {
            long long left = max(S[i], i > 1 ? T[i - 1] : 0LL);
            if (T[i] > left) ans += T[i] - left;
        }
        printf("%lld\n", ans);
        return 0;
    }
    int k = K - D; // number of non-dominated intervals to fire, 1 <= k <= M
    if (k >= M) {
        printf("0\n");
        return 0;
    }

    const int NEG = -1500000000;
    // dp[i][j]: max coverage using first i intervals, i kept, j fired among first i.
    int stride = k + 1;
    vector<int> dp((size_t)(M + 1) * stride, NEG);
    // best[c]: max dp[p][p-c] over p < q (disjoint from current i).
    vector<int> best(M + 1, NEG);
    // Monotone deques for intersecting transitions, one per diagonal c = p - j.
    int L = k + 2;
    size_t totalSlots = (size_t)(M + 1) * L;
    vector<int> dval(totalSlots, 0);
    vector<unsigned char> dpos(totalSlots, 0);
    vector<int> dhead(M + 1, 0), dtail(M + 1, 0);

    int q = 1;
    for (int i = 1; i <= M; i++) {
        while (q <= M && T[q] <= S[i]) {
            int p = q;
            int maxj = min(k, p - 1);
            size_t pbase = (size_t)p * stride;
            for (int j = 0; j <= maxj; j++) {
                int v = dp[pbase + j];
                if (v <= NEG / 2) continue;
                int c = p - j;
                if (v > best[c]) best[c] = v;
            }
            q++;
        }
        int maxj = min(k, i - 1);
        size_t base = (size_t)i * stride;
        // No previous kept interval: all first i-1 fired.
        if (i - 1 <= k) dp[base + i - 1] = (int)(T[i] - S[i]);
        long long leni = T[i] - S[i];
        for (int j = 0; j <= maxj; j++) {
            int c = i - 1 - j;
            long long cur = dp[base + j];
            if (c >= 1) {
                if (best[c] > NEG / 2) {
                    long long cand = (long long)best[c] + leni;
                    if (cand > cur) cur = cand;
                }
                int idx = c;
                int head = dhead[idx], tail = dtail[idx];
                size_t off = (size_t)idx * L;
                while (head < tail && (long long)c + (int)dpos[off + head] < q) head++;
                if (head < tail) {
                    long long cand = (long long)dval[off + head] + T[i];
                    if (cand > cur) cur = cand;
                }
                dhead[idx] = head;
            }
            dp[base + j] = (int)cur;
        }
        // Push row i into the diagonal deques.
        for (int j = 0; j <= maxj; j++) {
            int v = dp[base + j];
            if (v <= NEG / 2) continue;
            int c = i - j;
            int val = (int)((long long)v - T[i]);
            int idx = c;
            int head = dhead[idx], tail = dtail[idx];
            size_t off = (size_t)idx * L;
            while (head < tail && dval[off + tail - 1] <= val) tail--;
            dval[off + tail] = val;
            dpos[off + tail] = (unsigned char)j;
            tail++;
            dtail[idx] = tail;
        }
    }

    long long ans = 0;
    for (int n = 1; n <= M; n++) {
        int need = k - (M - n);
        if (need < 0 || need > k || need > n - 1) continue;
        int v = dp[(size_t)n * stride + need];
        if (v > NEG / 2 && v > ans) ans = v;
    }
    printf("%lld\n", ans);
    return 0;
}
