// BZOJ 4552 / Hydro bzoj-P4552   [TJOI2016 & HEOI2016] Sort    -- v2
//
// Problem: a[1..n] is a permutation of 1..n; m operations "0 l r" (sort a[l..r]
// ascending) and "1 l r" (sort descending); afterwards print a[q].
//
// ALGORITHM (unchanged from v1: binary search on the answer + 0/1 segment tree)
//   Fix a threshold x and map the permutation to b[i] = (a[i] >= x).  Inside any
//   segment the elements >= x are exactly the LARGEST ones, so sorting the segment
//   ascending just pushes every 1 of b to the right end (descending: to the left
//   end).  Hence one operation on b is "read the number of 1s in [l,r], then
//   overwrite [l,r] with 0...01...1 (asc) or 1...10...0 (desc)".  Let f(x) be the
//   value of b[q] after all m operations; f is non-increasing in x and the answer
//   is the largest x with f(x) = 1, found with log2(n) such simulations.
//   Complexity O((n + m log n) log n) time, O(n) memory.
//
// WHAT CHANGED versus v1 (same algorithm, smaller constants; v1 got 80/100 TLE)
//   * iterative segment tree on a power-of-two base (ACL layout) instead of a
//     recursive, std::vector backed one: no call overhead, no bounds re-checks,
//     node length comes from the level;
//   * ONE fused operation instead of three range operations.  v1 did one range
//     sum + two range assigns, each descending the boundary paths on its own.
//     Here the two boundary paths are pushed once, the canonical nodes of [l,r]
//     are collected once (that same collection yields the count), those very
//     nodes are painted, and the paths are pulled back up once;
//   * the lazy tag is a full "sort tag" (dir, k), packed in one int as k*2+dir:
//     the segment holds exactly k ones, packed at the front (dir=0) or at the
//     back (dir=1).  A plain 0/1 assign is the special case k=0 / k=len, and the
//     single node that straddles the split point is handled by ONE tag write
//     instead of an O(log n) descent (that descent was ~35% of the old run time);
//   * no per-test tree rebuild of the tag array: one plain fill per simulation;
//   * getchar() reader instead of 4e5 scanf calls (no hand written fread).
//
// Measured on n = m = 1e5 random queries: 1.11 s -> 0.47 s (same machine, -O2).
#include <cstdio>

namespace {

int n, m, q;
int *a;                        // permutation, 0-indexed
int *opv, *ql, *qr;            // the m operations, ranges stored half open
int SZ, LOGN;                  // SZ = power of two >= n, LOGN = log2(SZ)
int *d;                        // d[p] = number of 1s in p's segment (always exact)
int *lz;                       // lz[p]: -1 = no tag, else k * 2 + dir
unsigned char *bv;             // the 0/1 array of the current threshold

// ---------------------------------------------------------------- fast input
inline int readInt() {
    int c = getchar();
    while (c < '0' || c > '9') c = getchar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

// --------------------------------------------------------------- tree basics
// Whole node becomes uniform 0 / 1  (that is k = 0 / k = length).
inline void setAll(int p, int len, int v) {
    d[p] = v ? len : 0;
    lz[p] = v ? (len << 1) : 0;
}

// Push the sort tag of p onto its two children; half = length(p) / 2.
inline void pushNode(int p, int half) {
    int t = lz[p];
    if (t < 0) return;
    int k = t >> 1, dir = t & 1, c = p << 1;
    int fit = k < half ? k : half;               // ones that fit into one child
    if (dir) { d[c] = k - fit; d[c | 1] = fit; } // ones packed at the back
    else     { d[c] = fit;     d[c | 1] = k - fit; }
    lz[c] = (d[c] << 1) | dir;
    lz[c | 1] = (d[c | 1] << 1) | dir;
    lz[p] = -1;
}

void buildTree() {
    const int top = SZ + 1;
    for (int i = 1; i <= top; ++i) lz[i] = -1;   // internal nodes (plus one spare)
    for (int i = 0; i < n; ++i) d[SZ + i] = bv[i];
    for (int i = n; i < SZ; ++i) d[SZ + i] = 0;
    for (int p = SZ - 1; p >= 1; --p) d[p] = d[p << 1] + d[p << 1 | 1];
}

// The last rem positions of node p become 1, the rest become 0 (0 < rem < len).
inline void splitSuffix(int p, int rem) { d[p] = rem; lz[p] = (rem << 1) | 1; }

// The first rem positions of node p become 1, the rest become 0 (0 < rem < len).
inline void splitPrefix(int p, int rem) { d[p] = rem; lz[p] = rem << 1; }

// ------------------------------------------------------------------ one sort
// Sort [l, r) of the 0/1 array: dir = 0 ascending (1s go right), 1 descending.
inline void oneOp(int l, int r, int dir) {
    const int L = l + SZ, R = r + SZ;
    // 1. push both boundary paths top-down, so every canonical node is exact
    for (int i = LOGN; i >= 1; --i) {
        int half = 1 << (i - 1);
        pushNode(L >> i, half);
        pushNode((R - 1) >> i, half);
    }
    // 2. canonical decomposition of [L, R) in leaf order; this also counts the 1s
    int cl[40], cr[40], cln[40], crn[40];
    int nl = 0, nr = 0, cnt = 0, levLen = 1;
    for (int A = L, B = R; A < B; A >>= 1, B >>= 1, levLen <<= 1) {
        if (A & 1) { cl[nl] = A; cln[nl] = levLen; ++nl; cnt += d[A]; ++A; }
        if (B & 1) { --B; cr[nr] = B; crn[nr] = levLen; ++nr; cnt += d[B]; }
    }
    if (cnt == 0 || cnt == r - l) return;        // already in the sorted 0/1 shape
    // 3. paint: the cnt positions at one end become 1, everything else becomes 0
    int rem = cnt;
    if (dir == 0) {                              // ascending: 1s at the right end
        for (int j = 0; j < nr; ++j) {           // cr[] is rightmost first
            int ln = crn[j], p = cr[j];
            if (rem >= ln) { setAll(p, ln, 1); rem -= ln; }
            else if (rem == 0) setAll(p, ln, 0);
            else { splitSuffix(p, rem); rem = 0; }
        }
        for (int k = nl - 1; k >= 0; --k) {      // cl[] backwards
            int ln = cln[k], p = cl[k];
            if (rem >= ln) { setAll(p, ln, 1); rem -= ln; }
            else if (rem == 0) setAll(p, ln, 0);
            else { splitSuffix(p, rem); rem = 0; }
        }
    } else {                                     // descending: 1s at the left end
        for (int j = 0; j < nl; ++j) {           // cl[] is leftmost first
            int ln = cln[j], p = cl[j];
            if (rem >= ln) { setAll(p, ln, 1); rem -= ln; }
            else if (rem == 0) setAll(p, ln, 0);
            else { splitPrefix(p, rem); rem = 0; }
        }
        for (int k = nr - 1; k >= 0; --k) {      // cr[] backwards
            int ln = crn[k], p = cr[k];
            if (rem >= ln) { setAll(p, ln, 1); rem -= ln; }
            else if (rem == 0) setAll(p, ln, 0);
            else { splitPrefix(p, rem); rem = 0; }
        }
    }
    // 4. pull both boundary paths back up; a node holding a fresh tag is already exact
    for (int i = 1; i <= LOGN; ++i) {
        int p = L >> i;
        if (lz[p] < 0) d[p] = d[p << 1] + d[p << 1 | 1];
        int u = (R - 1) >> i;
        if (u != p && lz[u] < 0) d[u] = d[u << 1] + d[u << 1 | 1];
    }
}

// True iff position q holds 1 after all m sorts, with threshold x.
bool feasible(int x) {
    for (int i = 0; i < n; ++i) bv[i] = (a[i] >= x);
    buildTree();
    for (int k = 0; k < m; ++k) {
        int l = ql[k], r = qr[k];
        if (r - l <= 1) continue;                // a single cell never moves
        oneOp(l, r, opv[k]);
    }
    // point query: push the root-to-leaf path so the leaf itself is exact
    int p = 1, len = SZ;
    for (int dep = 0; dep < LOGN; ++dep) {
        pushNode(p, len >> 1);
        p = (p << 1) | ((q >> (LOGN - 1 - dep)) & 1);
        len >>= 1;
    }
    return d[p] != 0;
}

}  // namespace

int main() {
    n = readInt(); m = readInt();
    a = new int[n];
    for (int i = 0; i < n; ++i) a[i] = readInt();
    opv = new int[m]; ql = new int[m]; qr = new int[m];
    for (int k = 0; k < m; ++k) {
        int o = readInt(), l = readInt(), r = readInt();
        if (l > r) { int t = l; l = r; r = t; }
        opv[k] = o; ql[k] = l - 1; qr[k] = r;     // half open [l-1, r)
    }
    q = readInt() - 1;

    SZ = 1; LOGN = 0;
    while (SZ < n) { SZ <<= 1; ++LOGN; }
    d = new int[2 * SZ + 2];
    lz = new int[2 * SZ + 2];
    bv = new unsigned char[n + 2];

    int lo = 1, hi = n, ans = 1;                 // a is a permutation of 1..n
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (feasible(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
