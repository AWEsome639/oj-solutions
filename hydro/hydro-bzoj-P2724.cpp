#include <bits/stdc++.h>
// bzoj-P2724 [Violet 6] Pu Gong Ying (dandelion) -- online range mode.
//
// Task (site statement, verbatim): array a[1..n] of positive ints; m queries
// [l,r]; answer the value occurring most often in [l,r]; on a tie answer the
// SMALLEST such value.  The algorithm MUST be online.
// Query input is encoded: with x = previous answer (x = 0 for the first
// query), l = ((l0 + x - 1) mod n) + 1 and r = ((r0 + x - 1) mod n) + 1;
// if l > r swap them.  n <= 40000, m <= 50000, 1 <= a_i <= 1e9.
//
// Algorithm: sqrt decomposition.
//   * compress values in ascending order -> "smallest value on tie" ==
//     "smallest compressed id on tie".
//   * block size BS, nb = ceil(n/BS); modeV[i][j] = mode (smallest id on
//     ties) of the whole blocks i..j.
//   * pref[b][v] = occurrences of value v in blocks 0..b-1, stored as
//     unsigned short (max count is n = 40000 < 65536) -> (nb+1)*D*2 bytes.
//   * query [l,r], bl = block(l), br = block(r):
//       - scan the two end pieces (each <= BS positions) counting them
//         locally and collecting the candidate list;
//       - if there is a core (blocks bl+1..br-1), seed the best with the
//         core mode and its core count;
//       - for every candidate v: total = local + core count (O(1) via
//         pref), keep (max count, min id).
//     The candidate set is sufficient: a value occurring only inside the
//     core is dominated (in both count and id) by the core mode.
//
// Complexity: preprocess O(nb*n + nb*D); query O(BS); total well inside
// 1000 ms for n=4e4, m=5e4.  Memory ~26 MB.

using namespace std;

static const int MAXN = 40005;
static const int MAXD = 40005;
static const int MAXB = 330;   // ceil(40000 / 128) = 313

static int n, m, D, BS, NB;
static int raw[MAXN], a[MAXN], val[MAXD];

static unsigned short pref[MAXB + 1][MAXD];  // ~26 MB
static int modeV[MAXB][MAXB];
static int cnt[MAXD];
static int lcnt[MAXD];
static int cand[2 * MAXB + 16];

// ---------------------------------- input ---------------------------------
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (long long)(c - '0'); c = gc(); }
    out = (int)(neg ? -v : v);
    return true;
}

// --------------------------------- output ---------------------------------
static char obuf[1 << 20];
static int olen = 0;
static inline void flushOut() {
    if (olen > 0) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
}
static inline void writeInt(int x) {
    if (olen + 24 > (int)sizeof(obuf)) flushOut();
    char t[16];
    int k = 0;
    if (x == 0) t[k++] = '0';
    while (x > 0) { t[k++] = (char)('0' + x % 10); x /= 10; }
    while (k > 0) obuf[olen++] = t[--k];
    obuf[olen++] = '\n';
}

int main() {
    if (!readInt(n)) { flushOut(); return 0; }
    if (!readInt(m)) { flushOut(); return 0; }
    for (int i = 0; i < n; ++i) readInt(raw[i]);

    // coordinate compression, ascending (smaller id == smaller value)
    {
        static int tmp[MAXN];
        memcpy(tmp, raw, sizeof(int) * (size_t)n);
        sort(tmp, tmp + n);
        D = (int)(unique(tmp, tmp + n) - tmp);
        for (int i = 0; i < D; ++i) val[i] = tmp[i];
        for (int i = 0; i < n; ++i)
            a[i] = (int)(lower_bound(val, val + D, raw[i]) - val);
    }

    BS = 128;
    if (BS > n) BS = n;
    if (BS < 1) BS = 1;
    NB = (n + BS - 1) / BS;
    if (NB < 1) NB = 1;

    // pref[b][v] = occurrences of v in blocks 0..b-1
    memset(pref[0], 0, sizeof(unsigned short) * (size_t)D);
    for (int b = 0; b < NB; ++b) {
        memcpy(pref[b + 1], pref[b], sizeof(unsigned short) * (size_t)D);
        int e = (b + 1) * BS; if (e > n) e = n;
        for (int p = b * BS; p < e; ++p) ++pref[b + 1][a[p]];
    }

    // modeV[i][j] = mode of whole blocks i..j (smallest id on ties)
    for (int i = 0; i < NB; ++i) {
        memset(cnt, 0, sizeof(int) * (size_t)D);
        int bv = -1, bc = 0;
        for (int p = i * BS; p < n; ++p) {
            int v = a[p];
            int c = ++cnt[v];
            if (c > bc || (c == bc && v < bv)) { bc = c; bv = v; }
            if (((p + 1) % BS) == 0) {
                int j = (p + 1) / BS - 1;
                modeV[i][j] = bv;
            }
        }
        modeV[i][NB - 1] = bv;
    }

    int x = 0;
    for (int q = 0; q < m; ++q) {
        int l0, r0;
        if (!readInt(l0)) break;
        if (!readInt(r0)) break;
        int l = (int)(((long long)l0 + x - 1) % n) + 1;
        int r = (int)(((long long)r0 + x - 1) % n) + 1;
        if (l > r) { int t = l; l = r; r = t; }
        int L = l - 1, R = r - 1;
        int bl = L / BS, br = R / BS;

        int cn = 0;
        int e1 = (bl + 1) * BS; if (e1 > n) e1 = n;
        if (e1 > R + 1) e1 = R + 1;
        for (int p = L; p < e1; ++p) {
            int v = a[p];
            if (lcnt[v] == 0) { lcnt[v] = 1; cand[cn++] = v; }
            else ++lcnt[v];
        }
        if (br > bl) {
            for (int p = br * BS; p <= R; ++p) {
                int v = a[p];
                if (lcnt[v] == 0) { lcnt[v] = 1; cand[cn++] = v; }
                else ++lcnt[v];
            }
        }

        int bv = -1, bc = 0;
        const bool hasCore = (br >= bl + 2);
        if (hasCore) {
            int mv = modeV[bl + 1][br - 1];
            int cm = (int)pref[br][mv] - (int)pref[bl + 1][mv];
            bv = mv; bc = cm;
        }

        for (int k = 0; k < cn; ++k) {
            int v = cand[k];
            int c = lcnt[v];
            lcnt[v] = 0;                 // leave array clean for next query
            if (hasCore) c += (int)pref[br][v] - (int)pref[bl + 1][v];
            if (c > bc || (c == bc && v < bv)) { bc = c; bv = v; }
        }

        x = val[bv];                     // bv >= 0: the range is never empty
        writeInt(x);
    }
    flushOut();
    return 0;
}
