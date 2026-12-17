#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

static char gridStr[1505];
static char moves[5000005];

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    vector<string> rows(n);
    for (int i = 0; i < n; ++i) {
        scanf("%s", gridStr);
        rows[i] = gridStr;
    }
    scanf("%s", moves);

    int x = 0, y = 0;
    int minx = 0, maxx = 0, miny = 0, maxy = 0;
    for (int t = 0; t < k; ++t) {
        char c = moves[t];
        if (c == 'w') --x;
        else if (c == 's') ++x;
        else if (c == 'a') --y;
        else ++y;
        if (x < minx) minx = x;
        if (x > maxx) maxx = x;
        if (y < miny) miny = y;
        if (y > maxy) maxy = y;
    }
    int sx = maxx - minx + 1;
    int sy = maxy - miny + 1;
    if (sx > n || sy > m) {
        printf("0\n");
        return 0;
    }

    // Template: relative cells visited by the path, normalized to (x-minx, y-miny)
    int Ws = (sy + 63) / 64;
    vector<ull> tmask((size_t)sx * Ws, 0);
    x = 0; y = 0;
    tmask[(size_t)(-minx) * Ws + ((-miny) >> 6)] |= 1ULL << ((-miny) & 63);
    for (int t = 0; t < k; ++t) {
        char c = moves[t];
        if (c == 'w') --x;
        else if (c == 's') ++x;
        else if (c == 'a') --y;
        else ++y;
        int i = x - minx, j = y - miny;
        tmask[(size_t)i * Ws + (j >> 6)] |= 1ULL << (j & 63);
    }

    // Estimate 64-bit word operations per check in both orientations; pick the cheaper one
    long long costKeep = 0;
    for (int i = 0; i < sx; ++i) {
        int first = -1, last = -1;
        for (int w = 0; w < Ws; ++w) {
            if (tmask[(size_t)i * Ws + w]) {
                if (first < 0) first = w;
                last = w;
            }
        }
        if (first >= 0) costKeep += last - first + 1;
    }
    long long costTrans = 0;
    {
        vector<int> first(sy, -1), last(sy, -1);
        for (int i = 0; i < sx; ++i) {
            const ull* row = &tmask[(size_t)i * Ws];
            for (int w = 0; w < Ws; ++w) {
                ull v = row[w];
                if (!v) continue;
                for (int b = 0; b < 64; ++b) {
                    if ((v >> b) & 1ULL) {
                        int j = w * 64 + b;
                        if (j >= sy) break;
                        int wi = i >> 6;
                        if (first[j] < 0) first[j] = wi;
                        last[j] = wi;
                    }
                }
            }
        }
        for (int j = 0; j < sy; ++j)
            if (first[j] >= 0) costTrans += last[j] - first[j] + 1;
    }
    bool trans = (costTrans < costKeep);

    int N = trans ? m : n;
    int M = trans ? n : m;
    int Trows = trans ? sy : sx;
    int Tcols = trans ? sx : sy;

    // Obstacles packed into row bitsets
    int Wg = (M + 63) / 64 + 1;
    vector<ull> grid((size_t)N * Wg, 0);
    if (!trans) {
        for (int i = 0; i < n; ++i) {
            const string& r = rows[i];
            ull* g = &grid[(size_t)i * Wg];
            for (int j = 0; j < m; ++j)
                if (r[j] == '1') g[j >> 6] |= 1ULL << (j & 63);
        }
    } else {
        for (int i = 0; i < n; ++i) {
            const string& r = rows[i];
            for (int j = 0; j < m; ++j)
                if (r[j] == '1')
                    grid[(size_t)j * Wg + (i >> 6)] |= 1ULL << (i & 63);
        }
    }

    // Template split into per-row lists of nonzero words
    int Wt = (Tcols + 63) / 64;
    vector<int> rowStart(Trows + 1, 0);
    vector<int> wIdx;
    vector<ull> wVal;
    wIdx.reserve((size_t)Trows * Wt);
    wVal.reserve((size_t)Trows * Wt);
    for (int i = 0; i < Trows; ++i) {
        for (int w = 0; w < Wt; ++w) {
            ull v;
            if (!trans) {
                v = tmask[(size_t)i * Ws + w];
            } else {
                v = 0;
                // Transposed row i = original column i; extract bits from original mask
                int base = i >> 6, bit = i & 63;
                int jmax = min(sx, w * 64 + 64);
                for (int j = w * 64; j < jmax; ++j) {
                    if ((tmask[(size_t)j * Ws + base] >> bit) & 1ULL)
                        v |= 1ULL << (j - w * 64);
                }
            }
            if (v) {
                wIdx.push_back(w);
                wVal.push_back(v);
            }
        }
        rowStart[i + 1] = (int)wIdx.size();
    }

    vector<unsigned char> rowEmpty(N, 0);
    for (int i = 0; i < N; ++i) {
        bool any = false;
        const ull* gp = &grid[(size_t)i * Wg];
        for (int w = 0; w < Wg; ++w) if (gp[w]) { any = true; break; }
        rowEmpty[i] = any ? 0 : 1;
    }
    long long ans = 0;
    int maxpx = N - Trows, maxpy = M - Tcols;
    for (int px = 0; px <= maxpx; ++px) {
        for (int py = 0; py <= maxpy; ++py) {
            int sh = py & 63;
            int base = py >> 6;
            bool ok = true;
            for (int r = 0; r < Trows; ++r) {
                int st = rowStart[r], en = rowStart[r + 1];
                if (st == en) continue;
                if (rowEmpty[px + r]) continue;
                const ull* gp = &grid[(size_t)(px + r) * Wg];
                for (int t = st; t < en; ++t) {
                    int wi = wIdx[t];
                    ull seg;
                    if (sh == 0) seg = gp[base + wi];
                    else seg = (gp[base + wi] >> sh) | (gp[base + wi + 1] << (64 - sh));
                    if (seg & wVal[t]) { ok = false; break; }
                }
                if (!ok) break;
            }
            if (ok) ++ans;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
