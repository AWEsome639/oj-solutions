// LOJ-2163 "POI2011 R2" Tree Rotations
// Source: POI 2011 Round 2 Day 2 A.
// Limits: 160 ms / 256 MiB, checker = lines (exact token comparison is not needed,
// the answer is a single integer).
//
// ---------------------------------------------------------------------------
// Problem model
// ---------------------------------------------------------------------------
// A full binary tree with n leaves (values 1..n, a permutation) is given in
// preorder:
//   - a leaf is one integer p (1 <= p <= n);
//   - an internal node is 0, then the left subtree, then the right subtree.
// At every internal node we may swap its two children. The "crown" is the
// left-to-right sequence of leaf values. Minimize the inversion number of the
// crown.
//
// ---------------------------------------------------------------------------
// Derivation / proof
// ---------------------------------------------------------------------------
// Let an internal node v have left subtree L and right subtree R, and let
// X = #{(a,b) : a in L, b in R, a > b}.
//
// (1) The crown of the subtree rooted at v is crown(L) followed by crown(R)
//     (or crown(R) followed by crown(L) after a rotation at v).
// (2) Inversions entirely inside crown(L) or entirely inside crown(R) do not
//     depend on the rotation at v, and no inversion inside L or inside R can
//     be affected by rotations above v: a rotation at an ancestor only moves
//     the two whole blocks, it never interleaves two elements of one subtree.
//     Therefore the choices at v and inside L / R are independent, and the
//     optimum is the sum of the independent optima.
// (3) Cross inversions before rotating: exactly X. After rotating, the pairs
//     are (b,a) with b in R, a in L, and since all leaf values are distinct,
//     the number of such pairs is |L|*|R| - X. Hence v contributes
//         min(X, |L|*|R| - X).
// (4) So answer = sum over all internal nodes v of min(X_v, szL_v*szR_v - X_v).
//
// Computing X_v:
//   Keep, for every subtree, a dynamic (implicit) segment tree over the value
//   domain [1,n] storing the multiset of leaf values in that subtree.
//   Merge the two segment trees of L and R top-down. At a recursion node
//   covering [lo,hi] with children [lo,mid] and [mid+1,hi], all values in the
//   right half of L are larger than all values in the left half of R, so the
//   term sum(rightChildOfA) * sum(leftChildOfB) counts exactly the pairs
//   (a in L, b in R, a > b) whose values split at this recursion node. Every
//   pair a > b has a unique lowest segment where a and b go to different
//   halves, so summing this term over the whole merge counts every cross
//   inversion exactly once. Merging returns the union tree.
//   Complexity: each merge touches only nodes present in both trees; over the
//   whole tree this is O(n log n). Building one path per leaf is O(log n),
//   total O(n log n) time and O(n log n) memory. n <= 2e5 fits.
//
// ---------------------------------------------------------------------------
// Implementation notes
// ---------------------------------------------------------------------------
// - Parsing is iterative: a chain-shaped tree can have depth n, so a recursive
//   parser could overflow the stack. Node ids are created in preorder, so a
//   child always has a larger id than its parent; processing ids backwards
//   guarantees children are done before their parent.
// - Segment tree merge recurses only O(log n) deep.
// - The answer can be up to n*(n-1)/2 ~ 2e10, so all counters are 64-bit.
// - No silent clamping: every value is read exactly as described.

#include <cstdio>
#include <cstdint>

static const int MAXN = 200000 + 5;
static const int MAXTREE = 2 * MAXN;      // node count of a full binary tree
static const int MAXSEG = 4200000;        // n * (ceil(log2 n) + 1) + spare

static int n;
static int chL[MAXTREE], chR[MAXTREE];
static int leafVal[MAXTREE];              // 0 means internal node
static int segRoot[MAXTREE];
static long long dpAns[MAXTREE];

static int segL[MAXSEG], segR[MAXSEG], segSum[MAXSEG];
static int segTot;
static long long invCount;                // cross inversions of current merge

// ------------------------------- fast input -------------------------------
static char inBuf[1 << 20];
static int inPos = 0, inLen = 0;

static inline int readChar(void) {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static bool readInt(int &x) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = readChar(); }
    x = v * sign;
    return true;
}

// --------------------- dynamic segment tree on values ---------------------
// Insert one value p; returns the new root. Each call creates one path.
static int segInsert(int l, int r, int p) {
    int u = ++segTot;
    segL[u] = segR[u] = 0;
    segSum[u] = 1;
    if (l == r) return u;
    int mid = (l + r) >> 1;
    if (p <= mid) segL[u] = segInsert(l, mid, p);
    else          segR[u] = segInsert(mid + 1, r, p);
    return u;
}

// Merge trees a and b. While merging, accumulate the number of pairs
// (x in tree a, y in tree b, x > y) into invCount. Returns the union root.
static int segMerge(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    invCount += (long long)segSum[segR[a]] * segSum[segL[b]];
    segL[a] = segMerge(segL[a], segL[b]);
    segR[a] = segMerge(segR[a], segR[b]);
    segSum[a] += segSum[b];
    return a;
}

int main(void) {
    if (!readInt(n)) return 0;

    int total = 1;                        // node 0 is the root
    int v;
    readInt(v);
    if (v == 0) leafVal[0] = 0;
    else        leafVal[0] = v;

    // Iterative preorder parser.
    // Frame states: 0 = read left child, 1 = read right child, 2 = finished.
    static int stNode[MAXTREE];
    static unsigned char stPhase[MAXTREE];
    int sp = 0;
    if (v == 0) { stNode[0] = 0; stPhase[0] = 0; sp = 1; }

    while (sp > 0) {
        int u = stNode[sp - 1];
        if (stPhase[sp - 1] == 0) {
            int x; readInt(x);
            int c = total++;
            chL[u] = c;
            if (x == 0) {
                stPhase[sp - 1] = 1;
                stNode[sp] = c; stPhase[sp] = 0; ++sp;
            } else {
                leafVal[c] = x;
                stPhase[sp - 1] = 1;
            }
        } else if (stPhase[sp - 1] == 1) {
            int x; readInt(x);
            int c = total++;
            chR[u] = c;
            if (x == 0) {
                stPhase[sp - 1] = 2;
                stNode[sp] = c; stPhase[sp] = 0; ++sp;
            } else {
                leafVal[c] = x;
                stPhase[sp - 1] = 2;
            }
        } else {
            --sp;
        }
    }

    // Children always have larger ids than their parent (preorder creation),
    // so a reverse sweep is a valid bottom-up order.
    for (int u = total - 1; u >= 0; --u) {
        if (leafVal[u] != 0) {
            segRoot[u] = segInsert(1, n, leafVal[u]);
            dpAns[u] = 0;
        } else {
            int a = segRoot[chL[u]];
            int b = segRoot[chR[u]];
            long long szL = segSum[a];
            long long szR = segSum[b];
            long long crossAll = szL * szR;
            invCount = 0;
            segRoot[u] = segMerge(a, b);
            long long stay = invCount;            // inversions if not rotated
            long long flip = crossAll - invCount; // inversions if rotated
            long long best = stay < flip ? stay : flip;
            dpAns[u] = dpAns[chL[u]] + dpAns[chR[u]] + best;
        }
    }

    printf("%lld\n", dpAns[0]);
    return 0;
}
