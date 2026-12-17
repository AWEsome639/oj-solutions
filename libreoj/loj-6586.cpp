#include <bits/stdc++.h>
using namespace std;

struct Event {
    unsigned int x;
    int delta;
};

static void radixSortEvents(vector<Event>& a, vector<Event>& tmp) {
    const int B = 1 << 16;
    static int cnt[B];
    size_t n = a.size();
    tmp.resize(n);

    memset(cnt, 0, sizeof(cnt));
    for (size_t i = 0; i < n; ++i) ++cnt[a[i].x & 65535u];
    int sum = 0;
    for (int i = 0; i < B; ++i) { int c = cnt[i]; cnt[i] = sum; sum += c; }
    for (size_t i = 0; i < n; ++i) tmp[cnt[a[i].x & 65535u]++] = a[i];

    memset(cnt, 0, sizeof(cnt));
    for (size_t i = 0; i < n; ++i) ++cnt[tmp[i].x >> 16];
    sum = 0;
    for (int i = 0; i < B; ++i) { int c = cnt[i]; cnt[i] = sum; sum += c; }
    for (size_t i = 0; i < n; ++i) a[cnt[tmp[i].x >> 16]++] = tmp[i];
}

int main() {
    int p, h;
    if (scanf("%d %d", &p, &h) != 2) return 0;
    vector<vector<long long>> sc(p, vector<long long>(h));
    vector<vector<long long>> pref(p, vector<long long>(h + 1, 0));
    long long maxScore = LLONG_MIN;
    for (int i = 0; i < p; ++i) {
        for (int j = 0; j < h; ++j) {
            scanf("%lld", &sc[i][j]);
            if (sc[i][j] > maxScore) maxScore = sc[i][j];
        }
        sort(sc[i].begin(), sc[i].end());
        for (int j = 0; j < h; ++j) pref[i][j + 1] = pref[i][j] + sc[i][j];
    }
    long long maxL = max(1LL, maxScore);

    vector<int> best(p, p + 1);
    vector<Event> events, tmp;
    events.reserve((size_t)p * (2 * h + 2) * 3);
    tmp.reserve(events.capacity());

    for (int i = 0; i < p; ++i) {
        events.clear();
        events.push_back({1u, +1});
        events.push_back({(unsigned int)(maxL + 1), -1});

        for (int j = 0; j < p; ++j) {
            if (j == i) continue;
            long long knots[110];
            int kn = 0;
            knots[kn++] = 1;
            int ai = 0, bj = 0;
            while (ai < h || bj < h) {
                long long v;
                if (bj == h || (ai < h && sc[i][ai] <= sc[j][bj])) v = sc[i][ai++];
                else v = sc[j][bj++];
                if (v > 1 && v < maxL && v != knots[kn - 1]) knots[kn++] = v;
            }
            if (maxL > 1) knots[kn++] = maxL;

            int ci = 0, cj = 0;
            // values <= 1
            while (ci < h && sc[i][ci] <= 1) ++ci;
            while (cj < h && sc[j][cj] <= 1) ++cj;
            long long Ti = pref[i][ci] + 1LL * (h - ci);
            long long Tj = pref[j][cj] + 1LL * (h - cj);
            long long dL = Tj - Ti;

            bool have = false;
            long long curL = 0, curR = 0;
            auto emit = [&](long long a, long long b) {
                if (a > b) return;
                if (have && a <= curR + 1) {
                    if (b > curR) curR = b;
                } else {
                    if (have) {
                        events.push_back({(unsigned int)curL, +1});
                        events.push_back({(unsigned int)(curR + 1), -1});
                    }
                    have = true;
                    curL = a; curR = b;
                }
            };

            if (kn == 1) {
                if (dL <= 0) emit(1, 1);
            } else {
                for (int t = 1; t < kn; ++t) {
                    long long L = knots[t - 1], R = knots[t];
                    while (ci < h && sc[i][ci] <= R) ++ci;
                    while (cj < h && sc[j][cj] <= R) ++cj;
                    Ti = pref[i][ci] + R * (long long)(h - ci);
                    Tj = pref[j][cj] + R * (long long)(h - cj);
                    long long dR = Tj - Ti;
                    if (dL <= 0 && dR <= 0) {
                        emit(L, R);
                    } else if (dL > 0 && dR > 0) {
                        // none
                    } else if (dL <= 0 && dR > 0) {
                        long long s = (dR - dL) / (R - L);
                        // s > 0
                        long long r = L + (-dL) / s;
                        if (r > R) r = R;
                        if (r >= L) emit(L, r);
                    } else { // dL > 0 && dR <= 0
                        long long s = (dL - dR) / (R - L); // -slope > 0
                        long long l = L + (dL + s - 1) / s;
                        if (l < L) l = L;
                        if (l <= R) emit(l, R);
                    }
                    dL = dR;
                }
            }
            if (have) {
                events.push_back({(unsigned int)curL, +1});
                events.push_back({(unsigned int)(curR + 1), -1});
            }
        }

        radixSortEvents(events, tmp);
        long long cur = 0;
        int mn = p + 1;
        size_t m = events.size();
        for (size_t k = 0; k < m; ) {
            unsigned int x = events[k].x;
            int delta = 0;
            while (k < m && events[k].x == x) { delta += events[k].delta; ++k; }
            cur += delta;
            if ((long long)x <= maxL && cur < mn) mn = (int)cur;
        }
        best[i] = mn;
    }

    for (int i = 0; i < p; ++i) printf("%d\n", best[i]);
    return 0;
}
