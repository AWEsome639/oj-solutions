// LOJ #2334 "JOI 2017 Final - The Kingdom of JOIOI"
// apiId = displayId = 2334.  checker = lines, fileIo = empty (no freopen).
// Time limit 4000 ms, memory limit 256 MB, H,W <= 2000 (up to 4e6 cells).
//
// ---------------------------------------------------------------------------
// 1. Shape of a valid partition
// ---------------------------------------------------------------------------
// Each province must be 4-connected and, inside every single row and every
// single column, the cells of one province must form one contiguous block.
// Under these conditions the boundary between the provinces is a monotone
// staircase from one corner to the opposite corner: after rotating the board,
// one province is exactly
//     A(p) = { (r, c) : 0 <= c < p_r },   p_0 >= p_1 >= ... >= p_{h-1},
// and the other province is its complement (the row suffixes).  A non-monotone
// sequence would create a column in which one province appears in two
// separated blocks, and a second staircase would disconnect one province.
// Only two diagonal families exist (top-right->bottom-left and
// top-left->bottom-right), and the two provinces are interchangeable.  This
// characterization was also validated by exhaustive enumeration of ALL valid
// colorings on small boards against the enumeration of all staircase cuts.
//
// ---------------------------------------------------------------------------
// 2. Candidate bound X for one orientation
// ---------------------------------------------------------------------------
// Let g = the minimum value of the whole grid.  In any partition g lies in
// one of the two provinces; rotating by 180 degrees swaps the two sides of a
// staircase, and rotating by 90 degrees turns one diagonal family into the
// other, so with the four rotations it is enough to decide, for each rotation:
//
//   does a staircase cut exist whose *prefix* province contains a cell equal
//   to g, and whose two provinces both have range <= X ?
//
// If the prefix province contains g then its minimum is g, hence its range is
// <= X exactly when every prefix cell is <= g + X (all values are >= g).
// Therefore p_r <= a_r, where a_r = length of the longest prefix of row r
// consisting only of values <= g + X, i.e. the last p with
// prefix-max(r, p) <= g + X.
//
// Among all non-increasing sequences p with p_r <= a_r and p_{h-1} <= w-1
// (suffix province non-empty), take the pointwise maximum.  The monotonicity
// constraint is p_r >= p_{r+1} (an upper row may keep a LONGER prefix), so a
// row is limited only by rows above it:
//     p*_r = min(a_0, ..., a_r)            for r < h-1,
//     p*_{h-1} = min(a_0, ..., a_{h-1}, w-1).
// Any admissible p satisfies p_r <= p*_r, and a larger prefix means a smaller
// suffix, so every suffix set of p* is a subset of the corresponding suffix
// set of p.  Hence the suffix province of p* has the smallest possible range,
// and the answer for this orientation is feasible iff range(suffix(p*)) <= X
// and p*_0 >= 1 (prefix province non-empty).  Because all prefix cells are
// <= g + X by construction, the prefix province always satisfies its bound.
//
// Feasibility is monotone in X (a_r is non-decreasing in X, p* is
// non-decreasing, suffix ranges only shrink), so X is binary searched.
//
// ---------------------------------------------------------------------------
// 3. Complexity / subtasks
// ---------------------------------------------------------------------------
// Per rotation: O(h*w) to build prefix-max and suffix-min/max tables, then
// O(log V) checks of O(h log w) each (V = maxA - minA <= 1e9).  Four
// rotations: about 4*12e6 table entries + 120*22e3 binary-search steps, far
// inside 4 s.  Peak memory ~96 MB (two grids + three tables of h*(w+1) ints).
// Subtask coverage: subtask 1 (H,W <= 10), subtask 2 (H,W <= 200) and
// subtask 3 (H,W <= 2000) are all covered by the same bound.
// All value arithmetic fits in 32-bit int (values <= 1e9, differences <= 1e9);
// g + X is computed in 64-bit to avoid any intermediate overflow.
//
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

// ------------------------------- fast input -------------------------------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

// ------------------------------- global data ------------------------------
static int H, W;
static vector<int> A;              // original grid, H*W, row major
static vector<int> B;              // grid of the current rotation, ch*cw
static vector<int> prMax;          // prefix max,  index (i,p) = i*(cw+1)+p
static vector<int> suMax, suMin;   // suffix max/min, same layout
static int ch, cw;                 // current rotation dimensions
static int gmin, gmax;             // global min / max (rotation invariant)

// Prefix max of length p covers columns [0, p); entry p = 0 is empty (-inf).
// Suffix min/max of length cw-p covers columns [p, cw); entry p = cw is empty.
static void build(void) {
    size_t n = (size_t)ch * (cw + 1);
    prMax.resize(n);
    suMax.resize(n);
    suMin.resize(n);
    for (int i = 0; i < ch; i++) {
        const int* row = &B[(size_t)i * cw];
        size_t base = (size_t)i * (cw + 1);
        prMax[base] = INT_MIN;
        int mx = INT_MIN;
        for (int p = 1; p <= cw; p++) {
            int v = row[p - 1];
            if (v > mx) mx = v;
            prMax[base + p] = mx;
        }
        suMax[base + cw] = INT_MIN;
        suMin[base + cw] = INT_MAX;
        int smx = INT_MIN, smn = INT_MAX;
        for (int p = cw - 1; p >= 0; p--) {
            int v = row[p];
            if (v > smx) smx = v;
            if (v < smn) smn = v;
            suMax[base + p] = smx;
            suMin[base + p] = smn;
        }
    }
}

// Largest p in [0, cw] with prefix-max(i, p) <= T.  prMax is non-decreasing.
static inline int aOf(size_t base, long long T) {
    int lo = 0, hi = cw;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if ((long long)prMax[base + mid] <= T) lo = mid; else hi = mid - 1;
    }
    return lo;
}

// Feasibility of bound X for the current rotation (prefix province holds gmin).
static bool feasible(int X) {
    long long T = (long long)gmin + X;
    int run = INT_MAX;                  // running min(a_0, ..., a_i) = p*_i
    int accMax = INT_MIN, accMin = INT_MAX;
    int p0 = -1;
    for (int i = 0; i < ch; i++) {
        size_t base = (size_t)i * (cw + 1);
        int a = aOf(base, T);
        if (a < run) run = a;
        int p = run;
        if (i == ch - 1 && p > cw - 1) p = cw - 1;   // suffix province non-empty
        if (i == 0) p0 = p;
        if (p < cw) {                                // row suffix non-empty
            int mx = suMax[base + p];
            int mn = suMin[base + p];
            if (mx > accMax) accMax = mx;
            if (mn < accMin) accMin = mn;
        }
    }
    if (p0 < 1) return false;                        // prefix province empty
    return (long long)accMax - accMin <= X;
}

// Rotate B by 90 degrees clockwise: new[i][j] = old[ch-1-j][i].
static void rotate90(void) {
    int nh = cw, nw = ch;
    vector<int> C((size_t)nh * nw);
    for (int i = 0; i < nh; i++) {
        int* dst = &C[(size_t)i * nw];
        for (int j = 0; j < nw; j++)
            dst[j] = B[(size_t)(ch - 1 - j) * cw + i];
    }
    B.swap(C);
    ch = nh;
    cw = nw;
}

int main(void) {
    H = readInt();
    W = readInt();
    A.resize((size_t)H * W);
    gmin = INT_MAX;
    gmax = INT_MIN;
    for (size_t k = 0; k < A.size(); k++) {
        int v = readInt();
        A[k] = v;
        if (v < gmin) gmin = v;
        if (v > gmax) gmax = v;
    }
    int best = gmax - gmin;             // split at the last column: always valid
    B = A;
    ch = H;
    cw = W;
    for (int rot = 0; rot < 4; rot++) {
        build();
        int lo = 0, hi = gmax - gmin;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (feasible(mid)) hi = mid; else lo = mid + 1;
        }
        if (lo < best) best = lo;
        if (rot < 3) rotate90();
    }
    printf("%d\n", best);
    return 0;
}
