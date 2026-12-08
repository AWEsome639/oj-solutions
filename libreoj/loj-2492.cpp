// LOJ 2492 "BJOI2018 Binary" -- AC solution (offline write, no submission).
//
// Task: maintain a binary string s[1..n] (n <= 1e5).  Operations:
//   1 i     : flip s[i]
//   2 l r   : count substrings s[a..b] with l <= a <= b <= r whose digits can be
//             permuted (leading zeros allowed) into a number divisible by 3.
//
// Key fact (proved below, verified by exhaustive brute force for all L <= 14):
// A substring of length L with k ones is BAD (no permutation divisible by 3) iff
//   (B1) k == 1, or
//   (B2) k == L and L is odd  (all ones, odd length), or
//   (B3) k == L-1 and L is even (exactly one zero, even length).
// Everything else is good.
//
// Proof: the value mod 3 of a permutation equals sum_{p in S} 2^p with
// 2^p = (-1)^p (mod 3), S = chosen positions of ones, |S| = k.  Let a = ceil(L/2)
// even positions and b = floor(L/2) the count of odd positions; with e = #ones
// placed on even positions,
// e ranges over [max(0,k-b), min(a,k)] and the condition is 2e-k == 0 (mod 3),
// i.e. e == -k (mod 3).  The interval contains >= 3 consecutive values unless
// k <= 1 or k >= L-1; checking those cases gives exactly B1..B3.
//
// Counting: answer = total substrings - #bad.  Three bad families overlap only at
// single "1" (in B1 and B2) and at "10"/"01" (in B1 and B3), so
//   #bad = cntOne1 + (oddAllOnes - #ones) + (evenOneZero - #transitions).
// A segment tree keeps for every segment: length, #ones, leading/trailing zero and
// one runs, cntOne1 with prefix/suffix counts, exactly-one-zero substring counts
// split by length parity with prefix/suffix counts, odd-length all-ones counts and
// the number of adjacent unequal pairs.  Merge is a concatenation monoid.
// Complexity O((n + m) log n) time, O(n) memory.
#include <cstdio>
#include <cstring>

typedef long long ll;

static inline int oddCnt(int m) { return (m + 1) >> 1; }   // count of odd  v in [1,m]
static inline int evenCnt(int m) { return m >> 1; }        // count of even v in [1,m]

struct Node {
    int len;
    int ones;
    int lz, rz;         // leading / trailing zero run
    int lo, ro;         // leading / trailing one run
    int pre1, suf1;     // non-empty prefixes / suffixes with exactly one '1'
    ll  c1;             // substrings with exactly one '1'
    int pre0[2], suf0[2];   // non-empty prefixes / suffixes with exactly one '0', by parity
    ll  c0p[2];         // substrings with exactly one '0', by length parity
    ll  onesOdd;        // all-'1' substrings of odd length
    int trans;          // adjacent unequal pairs inside the segment
    int firstb, lastb;
};

static void mergeNode(const Node &A, const Node &B, Node &C) {
    if (A.len == 0) { C = B; return; }
    if (B.len == 0) { C = A; return; }
    C.len = A.len + B.len;
    C.ones = A.ones + B.ones;
    C.lz = A.lz + (A.lz == A.len ? B.lz : 0);
    C.rz = B.rz + (B.rz == B.len ? A.rz : 0);
    C.lo = A.lo + (A.lo == A.len ? B.lo : 0);
    C.ro = B.ro + (B.ro == B.len ? A.ro : 0);
    C.firstb = A.firstb;
    C.lastb = B.lastb;
    C.trans = A.trans + B.trans + (A.lastb != B.firstb);

    // exactly one '1': cross case needs an all-zero prefix / suffix on the other side
    C.c1 = A.c1 + B.c1 + (ll)A.suf1 * B.lz + (ll)A.rz * B.pre1;
    C.pre1 = A.pre1 + (A.ones == 0 ? B.pre1 : (A.ones == 1 ? B.lz : 0));
    C.suf1 = B.suf1 + (B.ones == 0 ? A.suf1 : (B.ones == 1 ? A.rz : 0));

    // all-ones substrings of odd length: cross pairs with a+b odd
    C.onesOdd = A.onesOdd + B.onesOdd
        + (ll)oddCnt(A.ro) * evenCnt(B.lo) + (ll)evenCnt(A.ro) * oddCnt(B.lo);

    // exactly one '0', split by total length parity
    for (int par = 0; par < 2; par++) {
        ll v = A.c0p[par] + B.c0p[par];
        v += (ll)A.suf0[0] * (par == 0 ? evenCnt(B.lo) : oddCnt(B.lo));
        v += (ll)A.suf0[1] * (par == 0 ? oddCnt(B.lo) : evenCnt(B.lo));
        v += (ll)B.pre0[0] * (par == 0 ? evenCnt(A.ro) : oddCnt(A.ro));
        v += (ll)B.pre0[1] * (par == 0 ? oddCnt(A.ro) : evenCnt(A.ro));
        C.c0p[par] = v;
    }
    for (int par = 0; par < 2; par++) {
        int v = A.pre0[par];
        if (A.ones == A.len) {
            v += B.pre0[par ^ (A.len & 1)];
        } else if (A.ones == A.len - 1) {
            int q = par ^ (A.len & 1);
            v += (q ? oddCnt(B.lo) : evenCnt(B.lo));
        }
        C.pre0[par] = v;
    }
    for (int par = 0; par < 2; par++) {
        int v = B.suf0[par];
        if (B.ones == B.len) {
            v += A.suf0[par ^ (B.len & 1)];
        } else if (B.ones == B.len - 1) {
            int q = par ^ (B.len & 1);
            v += (q ? oddCnt(A.ro) : evenCnt(A.ro));
        }
        C.suf0[par] = v;
    }
}

static void setLeaf(Node &x, int b) {
    memset(&x, 0, sizeof(Node));
    x.len = 1;
    x.firstb = x.lastb = b;
    if (b == 0) {
        x.lz = 1; x.rz = 1;
        x.pre0[1] = 1; x.suf0[1] = 1;
        x.c0p[1] = 1;
    } else {
        x.ones = 1; x.lo = 1; x.ro = 1;
        x.pre1 = 1; x.suf1 = 1;
        x.c1 = 1;
        x.onesOdd = 1;
    }
}

// n <= 1e5 => S = next power of two <= 131072 => 2*S+1 <= 262145 nodes
static Node seg[2 * 131072 + 5];
static int S;

int main() {
    int n = 0;
    {
        int c = getchar();
        while (c < '0' || c > '9') c = getchar();
        while (c >= '0' && c <= '9') { n = n * 10 + (c - '0'); c = getchar(); }
    }
    S = 1;
    while (S < n) S <<= 1;
    for (int i = 0; i < S; i++) seg[S + i].len = 0;
    for (int i = 0; i < n; i++) {
        int c = getchar();
        while (c != '0' && c != '1') c = getchar();
        setLeaf(seg[S + i], c - '0');
    }
    for (int i = n; i < S; i++) {
        seg[S + i].len = 0;
        seg[S + i].ones = 0;
        seg[S + i].lz = seg[S + i].rz = 0;
        seg[S + i].lo = seg[S + i].ro = 0;
        seg[S + i].pre1 = seg[S + i].suf1 = 0;
        seg[S + i].c1 = 0;
        seg[S + i].pre0[0] = seg[S + i].pre0[1] = 0;
        seg[S + i].suf0[0] = seg[S + i].suf0[1] = 0;
        seg[S + i].c0p[0] = seg[S + i].c0p[1] = 0;
        seg[S + i].onesOdd = 0;
        seg[S + i].trans = 0;
        seg[S + i].firstb = seg[S + i].lastb = 0;
    }
    for (int i = S - 1; i >= 1; i--) mergeNode(seg[2 * i], seg[2 * i + 1], seg[i]);

    int m = 0;
    {
        int c = getchar();
        while (c < '0' || c > '9') c = getchar();
        while (c >= '0' && c <= '9') { m = m * 10 + (c - '0'); c = getchar(); }
    }
    for (int t = 0; t < m; t++) {
        int op = 0, x = 0, y = 0;
        int c = getchar();
        while (c < '0' || c > '9') c = getchar();
        while (c >= '0' && c <= '9') { op = op * 10 + (c - '0'); c = getchar(); }
        c = getchar();
        while (c < '0' || c > '9') c = getchar();
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
        if (op == 1) {
            int p = S + x - 1;
            int b = seg[p].firstb ^ 1;
            setLeaf(seg[p], b);
            for (p >>= 1; p >= 1; p >>= 1) mergeNode(seg[2 * p], seg[2 * p + 1], seg[p]);
        } else {
            c = getchar();
            while (c < '0' || c > '9') c = getchar();
            while (c >= '0' && c <= '9') { y = y * 10 + (c - '0'); c = getchar(); }
            Node acc, tmp;
            acc.len = 0;
            int L = x - 1 + S, R = y - 1 + S;
            Node la, ra;
            la.len = 0; ra.len = 0;
            while (L <= R) {
                if (L & 1) { mergeNode(la, seg[L], tmp); la = tmp; L++; }
                if (!(R & 1)) { mergeNode(seg[R], ra, tmp); ra = tmp; R--; }
                L >>= 1; R >>= 1;
            }
            mergeNode(la, ra, acc);
            ll total = (ll)acc.len * (acc.len + 1) / 2;
            ll bad = acc.c1 + (acc.onesOdd - acc.ones) + (acc.c0p[0] - acc.trans);
            printf("%lld\n", total - bad);
        }
    }
    return 0;
}
