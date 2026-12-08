// LibreOJ 2432 -- "POI2014 R1" Couriers
//
// Task: given a sequence p[1..n] and m queries [a,b], for each query print the
// value that occurs STRICTLY MORE THAN HALF of the time inside p[a..b], or 0
// if there is no such value.  n,m <= 5*10^5, 1 <= p_i <= n.
//
// ---------------------------------------------------------------------------
// ALGORITHM (derive + proof)
// ---------------------------------------------------------------------------
// 1) Uniqueness.  If v occurs more than (r-l+1)/2 times in a range, no other
//    value can do the same: cnt(u)+cnt(v) <= len and cnt(v) > len/2 imply
//    cnt(u) < len/2.  So the answer, when it exists, is unique.
//
// 2) Cancellation lemma.  Take any multiset S with cnt_S(v) > |S|/2 and remove
//    two elements that are DIFFERENT from each other.  Let S' = S \ {x,y},
//    x != y, N = |S|, N' = N-2.
//      - if x != v and y != v : cnt_{S'}(v) = cnt_S(v) > N/2 > N'/2.
//      - if exactly one of them is v : cnt_{S'}(v) = cnt_S(v)-1 > N/2-1 = N'/2.
//    So the strict-majority property survives every cancellation, and after
//    cancelling as long as possible the remaining multiset is either empty or
//    consists of copies of one value, which then must be v.  Hence: the value
//    left by a full cancellation is the majority value whenever a majority
//    exists.
//
// 3) Summary of a multiset.  Represent the result of "cancel pairs of distinct
//    elements until impossible" as a pair (cand, bal), bal >= 0, meaning
//    "bal copies of cand are left".  bal == 0 means "nothing left" (cand is
//    then irrelevant, we store 0).  Combining two summaries is itself a valid
//    cancellation of the union of the two reduced multisets:
//      combine((c1,b1),(c2,b2)):
//        b1 == 0            -> (c2,b2)
//        b2 == 0            -> (c1,b1)
//        c1 == c2           -> (c1,b1+b2)
//        b1 >  b2           -> (c1,b1-b2)
//        b2 >  b1           -> (c2,b2-b1)
//        b1 == b2 (c1 != c2)-> (0,0)          (all of them cancel)
//    Every step cancels only pairs of DIFFERENT values, i.e. it is a legal
//    cancellation step, so the invariant "the current summary is reachable
//    from the original multiset by legal cancellations" is preserved.  By (2),
//    if the original range has a majority v then the final summary has
//    cand == v and bal > 0.
//    NOTE: combine is commutative for the purpose of finding a majority, but
//    it is NOT idempotent and the reduced candidate is not unique when the
//    balance reaches 0 (e.g. [1,2,3] can reduce to 1 or 3).  That is harmless:
//    we only use the candidate as a filter and always verify it, see (5).
//
// 4) Segment tree.  Store one summary per node; a range decomposes into
//    O(log n) canonical nodes and we combine their summaries in the query.
//    Because every combine step is legal, order of combination is irrelevant
//    for correctness (see (3)).  Build O(n), query O(log n).
//
// 5) Verification is mandatory.  The cancelled candidate is NOT necessarily a
//    majority: [1,2,1,2,3] reduces to (3,1) but no value occurs > 2.5 times.
//    So for every query we count the candidate's exact occurrences in [l,r]
//    and answer it only if 2*count > length.  Occurrences are counted with two
//    binary searches in the sorted list of positions of that value (built once
//    with counting sort, since 1 <= p_i <= n).  If the filter returns bal == 0
//    no majority can exist, because a majority would leave bal > 0 by (2).
//
// Complexity: O(n + m log n) time, O(n) memory (measured 19 MiB peak with
// n = m = 5*10^5; the memory limit is 128 MB).  64-bit integers are not needed anywhere:
// all counts are <= 5*10^5 and 2*count <= 10^6.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <algorithm>

namespace {

const int MAXN = 500005;
// n <= 5*10^5  =>  SZ <= 2^19  =>  the tree needs 2*SZ <= 2^20 slots.
const int SEGN = 1 << 20;

int n, m;
int p[MAXN];
int cand[SEGN];   // segment tree, leaves start at offset SZ
int bal[SEGN];

int cntVal[MAXN];     // occurrences of each value
int startPos[MAXN + 1]; // startPos[v] .. startPos[v+1]-1 = positions of v
int posArr[MAXN];     // sorted positions (0-based), grouped by value
int cursor_[MAXN];

// input buffer
static char inbuf[1 << 16];
static int inLen = 0, inPos = 0;

inline int readByte() {
    if (inPos == inLen) {
        inLen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inbuf[inPos++];
}

inline int readInt() {
    int c = readByte();
    while (c != -1 && (c < '0' || c > '9')) c = readByte();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readByte();
    }
    return x;
}

// output buffer
static char outbuf[1 << 16];
static int outLen = 0;

inline void writeInt(int x) {
    if (x == 0) {
        outbuf[outLen++] = '0';
    } else {
        char tmp[12];
        int t = 0;
        while (x > 0) {
            tmp[t++] = (char)('0' + x % 10);
            x /= 10;
        }
        while (t > 0) outbuf[outLen++] = tmp[--t];
    }
    outbuf[outLen++] = '\n';
    if (outLen >= (1 << 16) - 16) {
        fwrite(outbuf, 1, outLen, stdout);
        outLen = 0;
    }
}

// combine summary (c1,b1) with (c2,b2); the result replaces (c1,b1)
inline void combine(int &c1, int &b1, int c2, int b2) {
    if (b2 == 0) return;
    if (b1 == 0) {
        c1 = c2;
        b1 = b2;
        return;
    }
    if (c1 == c2) {
        b1 += b2;
    } else if (b1 > b2) {
        b1 -= b2;
    } else if (b2 > b1) {
        c1 = c2;
        b1 = b2 - b1;
    } else {
        c1 = 0;
        b1 = 0;
    }
}

int main_impl() {
    n = readInt();
    m = readInt();
    int maxVal = n;
    for (int i = 0; i < n; i++) {
        p[i] = readInt();
        cntVal[p[i]]++;
        if (p[i] > maxVal) maxVal = p[i];
    }

    // counting sort of positions per value (values are in [1, maxVal])
    startPos[1] = 0;
    for (int v = 1; v <= maxVal; v++) {
        startPos[v + 1] = startPos[v] + cntVal[v];
        cursor_[v] = startPos[v];
    }
    for (int i = 0; i < n; i++) {
        int v = p[i];
        posArr[cursor_[v]++] = i;
    }

    // segment tree over p[0..n-1]
    int SZ = 1;
    while (SZ < n) SZ <<= 1;
    for (int i = 0; i < n; i++) {
        cand[SZ + i] = p[i];
        bal[SZ + i] = 1;
    }
    for (int i = n; i < SZ; i++) {
        cand[SZ + i] = 0;
        bal[SZ + i] = 0;
    }
    for (int i = SZ - 1; i >= 1; i--) {
        int c = cand[2 * i], b = bal[2 * i];
        combine(c, b, cand[2 * i + 1], bal[2 * i + 1]);
        cand[i] = c;
        bal[i] = b;
    }

    for (int q = 0; q < m; q++) {
        int a = readInt();
        int b = readInt();
        int l = a - 1;      // 0-based, inclusive
        int r = b;          // 0-based, exclusive
        int qc = 0, qb = 0;
        int L = l + SZ, R = r + SZ;
        while (L < R) {
            if (L & 1) {
                combine(qc, qb, cand[L], bal[L]);
                L++;
            }
            if (R & 1) {
                --R;
                combine(qc, qb, cand[R], bal[R]);
            }
            L >>= 1;
            R >>= 1;
        }
        if (qb == 0) {
            writeInt(0);
            continue;
        }
        int v = qc;
        const int *begin = posArr + startPos[v];
        const int *end = posArr + startPos[v + 1];
        int cnt = (int)(std::upper_bound(begin, end, r - 1) - begin)
                - (int)(std::lower_bound(begin, end, l) - begin);
        if (2 * cnt > r - l) writeInt(v);
        else writeInt(0);
    }
    if (outLen > 0) fwrite(outbuf, 1, outLen, stdout);
    return 0;
}

}  // namespace

int main() { return main_impl(); }
