// Hydro / Luogu P10455 "Genius Acm"
// Minimum number of contiguous segments such that every segment passes the
// quality check.
//
// For a segment of length L the checker may pick p = min(m, floor(L/2))
// disjoint pairs and the SPD of the segment is the MAXIMUM possible value of
// the sum of squared pair differences. A segment passes iff SPD <= k.
//
// ---------------------------------------------------------------------------
// Idea 1: how to compute the maximum pairing.
// Sort the segment: b[0] <= b[1] <= ... <= b[L-1]. The maximum is obtained by
// pairing the smallest with the largest: b[0] with b[L-1], b[1] with b[L-2],
// and so on (p pairs in total). Proof sketch: for four values a <= b <= c <= d
// the pairing (a,d),(b,c) is at least as good as (a,b),(c,d) and (a,c),(b,d):
//   (d-a)^2+(c-b)^2 - ((c-a)^2+(d-b)^2) = 2(b-a)(d-c) >= 0,
//   (d-a)^2+(c-b)^2 - ((b-a)^2+(d-c)^2) = 2(c-b)(d-a) >= 0,
// so repeatedly replacing a "non-extreme" pair by an extreme one never
// decreases the sum.
//
// Idea 2: monotonicity / greedy.
// Adding an element cannot decrease the SPD (any old pairing stays available,
// and if the pair count grows the old maximum can be extended with the new
// element and one previously unused element). Hence a subsegment of a valid
// segment is valid, so the set of valid right endpoints for a fixed left end
// is a prefix. Therefore "take the longest valid prefix, then restart" is
// optimal (exchange argument: any solution's first cut is not to the right of
// the greedy cut, and the suffix can only become easier).
//
// Idea 3: fast longest-prefix search (binary lifting + merge).
// For one segment keep its elements sorted in `sorted`. Try extension lengths
// p = 1, 2, 4, ...; the new block is sorted on its own and merged with the
// current sorted array in O(len) (instead of sorting everything again). If the
// extended segment fails, halve p.
//
// Complexity. For a segment of final length L: successful steps merge
// O(1+2+4+...+L) = O(L) elements; the final halving phase performs O(log L)
// merges, each over at most O(L) elements and O(min(m,L/2)) checked pairs, so
// O(L log L) per segment. Summing over all segments (sum L = n) gives
// O(n log n) time. Memory is O(n).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 500000 + 5;

static int n, m;
static long long K;
static int a[MAXN];
static int bufA[MAXN], bufB[MAXN], block[MAXN];

// True iff the SPD of the sorted array v[0..len) is <= K.
static inline bool ok(const int *v, int len) {
    int pairs = m;
    int half = len >> 1;
    if (pairs > half) pairs = half;
    long long sum = 0;
    int lo = 0, hi = len - 1;
    for (int t = 0; t < pairs; ++t) {
        long long d = (long long)v[hi] - (long long)v[lo];
        sum += d * d;
        if (sum > K) return false;   // all terms are non-negative
        ++lo;
        --hi;
    }
    return true;
}

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline long long readLL() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return neg ? -x : x;
}

static inline int readInt() { return (int)readLL(); }

int main() {
    int T = readInt();
    while (T--) {
        n = readInt();
        m = readInt();
        K = readLL();
        for (int i = 0; i < n; ++i) a[i] = readInt();

        int *sorted = bufA;   // sorted committed part [l, cur)
        int *tmp = bufB;      // merge destination
        int ans = 0;
        int l = 0;
        while (l < n) {
            int len = 0;
            int cur = l;
            int p = 1;
            while (p > 0 && cur < n) {
                int nxt = cur + p;
                if (nxt > n) nxt = n;
                int blen = nxt - cur;

                memcpy(block, a + cur, (size_t)blen * sizeof(int));
                sort(block, block + blen);

                int i = 0, j = 0, k = 0;
                while (i < len && j < blen) {
                    if (sorted[i] <= block[j]) tmp[k++] = sorted[i++];
                    else tmp[k++] = block[j++];
                }
                while (i < len) tmp[k++] = sorted[i++];
                while (j < blen) tmp[k++] = block[j++];

                int total = len + blen;
                if (ok(tmp, total)) {
                    int *sw = sorted;
                    sorted = tmp;
                    tmp = sw;
                    len = total;
                    cur = nxt;
                    p <<= 1;   // powers of two; a truncated candidate is
                               // still handled by nxt = min(n, cur + p)
                } else {
                    p >>= 1;
                }
            }
            ++ans;
            l = cur;
        }
        printf("%d\n", ans);
    }
    return 0;
}
