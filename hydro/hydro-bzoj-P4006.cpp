#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 1005;      // n <= 1000
static const int MAXP = 10;        // p <= 10
static const int MAXE = 7005;      // 2 * m <= 6000
static const int MAXMASK = 1 << MAXP;
static const int INF = 0x3f3f3f3f;

int n, m, p;
int estart[MAXN + 1];
int eto[MAXE], ew[MAXE];
int term[MAXP], chan[MAXP];
int dp[MAXMASK][MAXN];             // dp[mask][v]
int costArr[1 << MAXP];
int fArr[1 << MAXP];

/*
 * Radix heap on packed keys (dist << 32) | vertex.
 * Buckets are indexed by the highest bit where the distance differs from
 * the last popped distance, so the bucket count is tiny and every entry is
 * moved O(log C) times. Distances pushed along one run never decrease.
 */
static const int QB = 66;
static const int QCAP = 7005;
static unsigned long long qpool[QB][QCAP];
static int qsz[QB];
static unsigned long long qlast;

static inline void rhReset() {
    for (int i = 0; i < QB; ++i) qsz[i] = 0;
    qlast = 0;
}

static inline void rhPush(unsigned long long key) {
    unsigned long long d = key >> 32;
    int i = (d == qlast) ? 0 : (64 - __builtin_clzll(d ^ qlast));
    qpool[i][qsz[i]++] = key;
}

static inline unsigned long long rhPop() {
    if (qsz[0] == 0) {
        int i = 1;
        while (qsz[i] == 0) ++i;
        unsigned long long mn = qpool[i][0] >> 32;
        for (int j = 1; j < qsz[i]; ++j) {
            unsigned long long dd = qpool[i][j] >> 32;
            if (dd < mn) mn = dd;
        }
        qlast = mn;
        int cnt = qsz[i];
        for (int j = 0; j < cnt; ++j) {
            unsigned long long key = qpool[i][j];
            unsigned long long dd = key >> 32;
            int bi = (dd == qlast) ? 0 : (64 - __builtin_clzll(dd ^ qlast));
            qpool[bi][qsz[bi]++] = key;
        }
        qsz[i] = 0;
    }
    return qpool[0][--qsz[0]];
}

int main() {
    if (scanf("%d %d %d", &n, &m, &p) != 3) return 0;

    static int eu[MAXE], ev[MAXE], eww[MAXE];
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        --u;
        --v;
        eu[i] = u;
        ev[i] = v;
        eww[i] = w;
        ++estart[u + 1];
        ++estart[v + 1];
    }
    for (int i = 0; i < n; ++i) estart[i + 1] += estart[i];
    {
        static int cur[MAXN];
        for (int i = 0; i < n; ++i) cur[i] = estart[i];
        for (int i = 0; i < m; ++i) {
            int u = eu[i], v = ev[i], w = eww[i];
            eto[cur[u]] = v;
            ew[cur[u]] = w;
            ++cur[u];
            eto[cur[v]] = u;
            ew[cur[v]] = w;
            ++cur[v];
        }
    }

    static int rchan[MAXP], rterm[MAXP], freq[16];
    for (int i = 0; i < p; ++i) {
        int c, d;
        scanf("%d %d", &c, &d);
        rchan[i] = c;
        rterm[i] = d - 1;
        ++freq[c];
    }

    // A station whose channel contains only itself forces nothing at all,
    // so such terminals may be dropped; the vertex still stays in the graph.
    int q = 0;
    for (int i = 0; i < p; ++i)
        if (freq[rchan[i]] >= 2) {
            chan[q] = rchan[i];
            term[q] = rterm[i];
            ++q;
        }
    p = q;
    if (p == 0) {
        printf("0\n");
        return 0;
    }

    int full = 1 << p;
    for (int mask = 0; mask < full; ++mask)
        for (int v = 0; v < n; ++v) dp[mask][v] = INF;
    for (int i = 0; i < p; ++i) dp[1 << i][term[i]] = 0;

    for (int mask = 1; mask < full; ++mask) {
        if (mask & (mask - 1)) {
            // Combine two already shortest-path-closed subtrees meeting at v.
            for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
                int oth = mask ^ sub;
                if (sub < oth) continue;
                for (int v = 0; v < n; ++v) {
                    int a = dp[sub][v], b = dp[oth][v];
                    if (a < INF && b < INF) {
                        int s = a + b;
                        if (s < dp[mask][v]) dp[mask][v] = s;
                    }
                }
            }
        }
        // Multi-source shortest path closure (deterministic Dijkstra).
        rhReset();
        int qcount = 0;
        for (int v = 0; v < n; ++v)
            if (dp[mask][v] < INF) {
                rhPush(((unsigned long long)dp[mask][v] << 32) | (unsigned int)v);
                ++qcount;
            }
        while (qcount > 0) {
            unsigned long long key = rhPop();
            --qcount;
            int d = (int)(key >> 32);
            int u = (int)(key & 0xffffffffu);
            if (d != dp[mask][u]) continue;
            for (int i = estart[u]; i < estart[u + 1]; ++i) {
                int v = eto[i];
                int nd = d + ew[i];
                if (nd < dp[mask][v]) {
                    dp[mask][v] = nd;
                    rhPush(((unsigned long long)nd << 32) | (unsigned int)v);
                    ++qcount;
                }
            }
        }
    }

    // Compress channel ids and build the terminal mask of every channel.
    int chId[16];
    for (int i = 0; i < 16; ++i) chId[i] = -1;
    int C = 0;
    int pmask[16];
    memset(pmask, 0, sizeof(pmask));
    for (int i = 0; i < p; ++i) {
        if (chId[chan[i]] < 0) chId[chan[i]] = C++;
        pmask[chId[chan[i]]] |= (1 << i);
    }

    // costArr[S] = Steiner tree cost of all stations of the channel set S.
    int cmax = 1 << C;
    for (int S = 0; S < cmax; ++S) {
        int tm = 0;
        for (int b = 0; b < C; ++b)
            if ((S >> b) & 1) tm |= pmask[b];
        int best = INF;
        for (int v = 0; v < n; ++v)
            if (dp[tm][v] < best) best = dp[tm][v];
        costArr[S] = best;
    }

    // Partition the channels into connected components (sharing is allowed,
    // and the merged component is considered as one part, so this is exact).
    fArr[0] = 0;
    for (int S = 1; S < cmax; ++S) {
        fArr[S] = INF;
        for (int T = S; T; T = (T - 1) & S) {
            if (costArr[T] >= INF) continue;
            int rest = fArr[S ^ T];
            if (rest < INF && costArr[T] + rest < fArr[S]) fArr[S] = costArr[T] + rest;
        }
    }

    printf("%d\n", fArr[cmax - 1]);
    return 0;
}
