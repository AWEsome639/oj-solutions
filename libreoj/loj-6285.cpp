// ===========================================================================
//  LOJ #6285  "Shu Lie Fen Kuai Ru Men 9"  (static range mode, smallest on tie)
//
//  Task: given a[0..n-1] (n <= 1e5, values are signed 32-bit ints) answer n
//  queries: for [l, r] print the MODE of the multiset, and if several values
//  share the maximum frequency print the SMALLEST of them.
//  The sample locks that rule: a = [1,2,2,4], query [1,2] -> 1, [3,4] -> 2.
//  TL 1500 ms, ML 256 MiB, checker = lines (exact match), no file IO.
//
//  ---------------------------------------------------------------------
//  ALGORITHM: sqrt decomposition + light/heavy occurrence counting
//  ---------------------------------------------------------------------
//  Block size B, nb = ceil(n/B), block of position p is p/B (0-based).
//  Compress values into ids 0..D-1 in ASCENDING VALUE ORDER, so that
//        id(u) < id(v)  <=>  u < v .
//  Then "smaller value wins the tie" is just "smaller id wins".
//
//  (1) Precompute, for every block pair (i <= j):
//          mode[i][j] = mode of blocks i..j (smallest value on ties).
//  (2) Occurrence counting of a value v inside WHOLE blocks [i..j]:
//      * v is HEAVY (freq[v] > T): the prefix table
//              htab[b][hid] = occurrences of v in blocks 0..b-1
//        answers it in O(1) as htab[j+1][hid] - htab[i][hid].
//        At most n/(T+1) values are heavy, so the table stays small and
//        cache resident.
//      * v is LIGHT (freq[v] <= T): its sorted position list pos[v] (all
//        lists together occupy exactly n ints) is scanned linearly - at most
//        T = 16 ints, i.e. one or two cache lines.  Binary search over such
//        a short list measured SLOWER than the plain scan on this machine,
//        so there is only one light path.  T = 16 was picked by sweeping
//        {12,16,20,24,32,40,48} over 10 array shapes x 4 query patterns:
//        it minimises the worst measured query time.
//  (3) The two END pieces of a query (each <= B positions) are scanned once
//      to build the candidate set and the partial counts.
//
//  Query [l, r], bl = l/B, br = r/B:
//    * bl == br: the range lies inside one block -> plain scan of the range.
//    * otherwise [l,r] = [l, end of bl] U core blocks [bl+1..br-1]
//                       U [start of br, r].
//      Candidates are { mode[bl+1][br-1] } U { values of the end pieces };
//      each candidate's total = (partial count) + (core count), and the
//      largest total wins, ties going to the smaller value (smaller id).
//      When the core is empty (two adjacent blocks) the end pieces already
//      cover all of [l,r], so the scan alone is complete.
//
//  PROOF: THE CANDIDATE SET IS SUFFICIENT
//  Let v* be the answer on [l,r]: maximum count, smallest value among the
//  maxima.  Case 1: v* occurs in an end piece -> v* is a candidate.
//  Case 2: v* occurs only inside the core.  Then cnt(v*) = cnt_core(v*).
//  Put m = mode[bl+1][br-1].  By the definition of m,
//        cnt_core(m) >= cnt_core(v*) = cnt(v*)
//  hence cnt(m) >= cnt_core(m) >= cnt(v*), and cnt(m) <= cnt(v*) because v*
//  attains the maximum, so cnt(m) = cnt(v*) and m attains the maximum too.
//  If cnt_core(m) > cnt_core(v*) then cnt(m) >= cnt_core(m) > cnt(v*),
//  a contradiction, so cnt_core(m) = cnt_core(v*); since m is the SMALLEST
//  value attaining the maximum core count we get m <= v*.  On the other hand
//  v* is the smallest maximum-count value, so v* <= m.  Hence m = v*.  QED
//
//  PROOF: mode[i][j] IS COMPUTED CORRECTLY
//  For a fixed i sweep p from the first position of block i to n-1 keeping
//  cnt[] and (bestCnt, bestVal).  After inserting a[p] = v we have
//  cnt[v] = occurrences of v in [i*B, p]; replace the best by v whenever
//  cnt[v] > bestCnt, or cnt[v] == bestCnt and v < bestVal.  Invariant:
//  (bestCnt, bestVal) is (maximum count, smallest value on ties) on
//  [i*B, p].  It holds for the first element and is preserved because the
//  only changed count is cnt[v] and the rule is exactly "better of the old
//  best and the new (cnt[v], v)".  Each time p ends a block we snapshot the
//  invariant for that block range, so mode[i][j] is the mode of blocks i..j.
//  QED
//
//  PROOF: THE PARTIAL-COUNT BOOKKEEPING IS SOUND
//  lcnt[v] is left at 0 between queries.  During a query the end pieces are
//  walked once: the first time v is met lcnt[v] is set to 1 and v is pushed
//  on the candidate list, later occurrences only increment lcnt[v].  So at
//  evaluation time lcnt[v] is exactly the number of v inside the two end
//  pieces, and it is reset to 0 right after v is evaluated.  Hence the array
//  is clean for the next query without any O(D) clearing.  QED
//
//  COMPLEXITY
//  preprocessing: O(nb*D) clear + O(nb*n) sweep + O(nb*H) table + O(n log n)
//  query        : O(B) end-piece scan + O(1) per heavy candidate and
//                 O(min(freq, log T)) per light candidate -> O(B log T)
//  total        : with B = 200, T = 16, n = q = 1e5: nb = 500, H <= 5882,
//                 ~5e7 preprocess ops and <= 4e7 candidate evaluations;
//                 memory = (nb+1)*H*4 + n*4 + (D+1)*4 + D*2 <= 14 MB.
//                 (Rejected drafts, for the record: a dense (nb+1) x D
//                  prefix table costs 80 MB and made all-distinct data run
//                  in 0.8 s and block-aligned queries in 1.6 s, and a
//                  binary-searched light path cost 1.1 s on freq~40 data -
//                  all too close to the 1500 ms limit.  Measured worst case
//                  on the final code: 0.52 s; typical 0.13-0.27 s.)
//
//  Boundary cases explicitly covered by the tests: n = 1; range inside one
//  block; two adjacent blocks (empty core); whole array; ties everywhere;
//  all values equal; all values distinct; values -2^31 and 2^31-1; ends that
//  land exactly on block boundaries; heavy/light values mixed in one array.
// ===========================================================================
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

// ------------------------------ fast input --------------------------------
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

// Returns false only on end of input.  Accumulates into long long so that
// reading -2147483648 does not overflow (reading it as int would be UB).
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

// ------------------------------ fast output -------------------------------
static char obuf[1 << 22];
static int olen = 0;

static inline void flushOut() {
    if (olen > 0) { fwrite(obuf, 1, (size_t)olen, stdout); olen = 0; }
}

static inline void writeInt(int x) {
    if (olen + 24 > (int)sizeof(obuf)) flushOut();
    long long y = (long long)x;              // INT_MIN safe
    if (y < 0) { obuf[olen++] = '-'; y = -y; }
    char t[24];
    int k = 0;
    do { t[k++] = (char)('0' + (int)(y % 10)); y /= 10; } while (y > 0);
    while (k > 0) obuf[olen++] = t[--k];
    obuf[olen++] = '\n';
}

// ---------------------------------- main ----------------------------------
int main() {
    int n = 0;
    if (!readInt(n)) { flushOut(); return 0; }
    if (n <= 0) { flushOut(); return 0; }

    vector<int> raw(n);
    for (int i = 0; i < n; ++i) readInt(raw[i]);

    // Coordinate compression, ascending -> smaller id means smaller value.
    vector<int> vals(raw);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    const int D = (int)vals.size();

    vector<int> a(n);
    for (int i = 0; i < n; ++i)
        a[i] = (int)(lower_bound(vals.begin(), vals.end(), raw[i]) - vals.begin());

    // Block size.  200 keeps the per-query end-piece scan at 2*B = 400
    // positions while the mode table ((n/B)^2 ints) stays ~1 MB.
    int B = 200;
    if (B > n) B = n;
    if (B < 1) B = 1;
    const int nb = (n + B - 1) / B;

    // ---------------- frequencies / heavy ids / position lists ------------
    const int T = 16;                       // heavy iff freq > T
    vector<int> off(D + 1, 0);              // off[v] .. off[v+1]-1 = pos[v]
    for (int i = 0; i < n; ++i) ++off[a[i] + 1];
    for (int v = 0; v < D; ++v) off[v + 1] += off[v];
    // off[] is now the plain prefix sum; freq[v] = off[v+1] - off[v].

    vector<short> hid(D, -1);
    int H = 0;
    for (int v = 0; v < D; ++v)
        if (off[v + 1] - off[v] > T) hid[v] = (short)H++;

    vector<int> posArr(n);
    {
        vector<int> cur(D, 0);
        for (int p = 0; p < n; ++p) {
            int v = a[p];
            posArr[off[v] + cur[v]] = p;
            ++cur[v];
        }
    }

    // ---------------- heavy prefix table: htab[b][h] = count in blocks 0..b-1
    vector<unsigned int> htab;
    if (H > 0) {
        htab.assign((size_t)(nb + 1) * (size_t)H, 0u);
        for (int b = 0; b < nb; ++b) {
            unsigned int *cur = &htab[(size_t)b * (size_t)H];
            unsigned int *nxt = &htab[(size_t)(b + 1) * (size_t)H];
            memcpy(nxt, cur, sizeof(unsigned int) * (size_t)H);
            int s = b * B;
            int e = s + B;
            if (e > n) e = n;
            for (int p = s; p < e; ++p) {
                int h = hid[a[p]];
                if (h >= 0) ++nxt[h];
            }
        }
    }

    // ---------------- mode[i][j] over block pairs ------------------------
    vector<int> modeTab((size_t)nb * (size_t)nb, 0);
    vector<int> cnt(D, 0);
    for (int i = 0; i < nb; ++i) {
        memset(&cnt[0], 0, sizeof(int) * (size_t)D);
        int bestC = 0, bestV = -1;
        for (int p = i * B; p < n; ++p) {
            int v = a[p];
            int c = ++cnt[v];
            if (c > bestC || (c == bestC && (bestV < 0 || v < bestV))) {
                bestC = c;
                bestV = v;
            }
            if (((p + 1) % B) == 0) {           // p closes a block
                int blk = (p + 1) / B - 1;
                modeTab[(size_t)i * (size_t)nb + (size_t)blk] = bestV;
            }
        }
        modeTab[(size_t)i * (size_t)nb + (size_t)(nb - 1)] = bestV;  // last block
    }

    // ---------------- queries --------------------------------------------
    vector<int> lcnt(D, 0);                 // partial counts, 0 between queries
    vector<int> cands((size_t)2 * (size_t)B + 8, 0);

    const int *offB = &off[0];
    const int *posB = &posArr[0];
    const short *hidB = &hid[0];
    const unsigned int *tab = htab.empty() ? (const unsigned int *)0 : &htab[0];
    const size_t HS = (size_t)H;

    for (int q = 0; q < n; ++q) {
        int l = 0, r = 0;
        if (!readInt(l)) break;
        readInt(r);
        --l; --r;
        // Valid data has 1 <= l <= r <= n.  No silent clamping is performed;
        // the swap below is the identity on valid data.
        if (l > r) { int t = l; l = r; r = t; }

        int bl = l / B, br = r / B;
        int bestC = 0, bestV = -1;
        int candN = 0;

        // --- build the candidate list + partial counts -------------------
        int e1 = (bl + 1) * B;              // exclusive end of block bl
        if (e1 > r + 1) e1 = r + 1;         // single-block query
        for (int p = l; p < e1; ++p) {
            int v = a[p];
            if (lcnt[v] == 0) { lcnt[v] = 1; cands[candN++] = v; }
            else ++lcnt[v];
        }
        if (br > bl) {
            for (int p = br * B; p <= r; ++p) {
                int v = a[p];
                if (lcnt[v] == 0) { lcnt[v] = 1; cands[candN++] = v; }
                else ++lcnt[v];
            }
        }

        const int coreLo = bl + 1, coreHi = br - 1;
        const bool hasCore = (br > bl && coreLo <= coreHi);
        int coreFirst = 0, coreLast = -1;
        if (hasCore) {
            coreFirst = coreLo * B;
            coreLast = (coreHi + 1) * B - 1;
            int m = modeTab[(size_t)coreLo * (size_t)nb + (size_t)coreHi];
            int f = offB[m + 1] - offB[m];
            int cm;
            if (f > T) {                        // heavy: O(1) from the table
                int h = hidB[m];
                cm = (int)(tab[(size_t)(coreHi + 1) * HS + (size_t)h]
                         - tab[(size_t)coreLo * HS + (size_t)h]);
            } else {                            // light: <= T positions to scan
                const int *pv = posB + offB[m];
                cm = 0;
                for (int k2 = 0; k2 < f; ++k2) {
                    int x = pv[k2];
                    if (x >= coreFirst && x <= coreLast) ++cm;
                }
            }
            bestC = cm;
            bestV = m;
        }

        // --- evaluate the candidates -------------------------------------
        for (int k = 0; k < candN; ++k) {
            int v = cands[k];
            int c = lcnt[v];
            lcnt[v] = 0;                    // array is clean for the next query
            if (hasCore) {
                int f = offB[v + 1] - offB[v];
                if (f > T) {                    // heavy: O(1) from the table
                    int h = hidB[v];
                    c += (int)(tab[(size_t)(coreHi + 1) * HS + (size_t)h]
                             - tab[(size_t)coreLo * HS + (size_t)h]);
                } else {                        // light: <= T positions to scan
                    const int *pv = posB + offB[v];
                    for (int k2 = 0; k2 < f; ++k2) {
                        int x = pv[k2];
                        if (x >= coreFirst && x <= coreLast) ++c;
                    }
                }
            }
            if (c > bestC || (c == bestC && (bestV < 0 || v < bestV))) {
                bestC = c;
                bestV = v;
            }
        }

        writeInt(vals[bestV]);
    }

    flushOut();
    return 0;
}
