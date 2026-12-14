// Hydro problem 36533 / luogu P12241  [Lanqiao 2023 National C] Max Interval
// Task: given a[1..n], maximize (R-L+1) * min(a[L..R]) over all subarrays.
// Constraints: n <= 3e5, 1 <= a[i] <= 1e9.  Output one integer.
//
// Key claim
// ---------
// For every position i define
//     L[i] = nearest index j < i with a[j] < a[i]        (0 if none)
//     R[i] = nearest index j > i with a[j] < a[i]        (n+1 if none)
// and let W[i] = (L[i], R[i]) be the open interval between them.
// Then the answer equals  max_i a[i] * (R[i] - L[i] - 1).
//
// Proof of the upper bound: take any subarray [l, r].  Let j be the LEFTMOST
// position of [l, r] where the minimum is attained.  No element of (L[j], R[j])
// is smaller than a[j] (otherwise that element would be a strictly smaller
// neighbour closer than the recorded one), so every element of [l, r] is
// >= a[j] and min(l..r) = a[j].  Also L[j] < l (an index in (L[j], i) with
// value < a[j] would contradict that j is the leftmost minimum) and
// R[j] > r (same argument on the right).  Hence
//     (r - l + 1) * min(l..r) = (r - l + 1) * a[j] <= (R[j]-L[j]-1) * a[j].
//
// Proof that the bound is attained: W[i] contains a[i] and, by definition of
// L[i], R[i], no element of W[i] is < a[i]; therefore min(W[i]) = a[i] and the
// subarray W[i] itself scores a[i] * (R[i]-L[i]-1).  So the maximum over i is
// exactly the answer (ties are handled consistently: equal values simply
// split a block into adjacent windows of the same minimum).
//
// Computing L[i], R[i] in O(n)
// ----------------------------
// Keep a stack of indices whose values are strictly increasing.  When a[i]
// arrives, any stacked index with value >= a[i] can never be the nearest
// strictly-smaller element of a later position (a[i] is closer and no larger),
// so it is popped once and for all.  After the pops the top (if any) is
// exactly L[i].  The mirrored sweep from the right gives R[i].
//
// Complexity: O(n) time, O(n) memory (about 3.6 MB for n = 3e5).
// No recursion is used.  Output is exactly one line (single test case).

#include <cstdio>

static const int MAXN = 300000 + 5;

static int a[MAXN];
static int L[MAXN];
static int R[MAXN];
static int stk[MAXN];

// Buffered integer reader (standard C stdio only).  The buffer refill happens
// inside BOTH loops, so a number may be split across two buffer loads.
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int getChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;   // end of input
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = getChar();
    while (c >= 0 && c <= ' ') c = getChar();   // skip separators, -1 = EOF
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getChar();
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    // Left sweep: nearest strictly smaller element on the left.
    int top = 0;
    for (int i = 1; i <= n; ++i) {
        while (top > 0 && a[stk[top]] >= a[i]) --top;
        L[i] = (top > 0) ? stk[top] : 0;
        stk[++top] = i;
    }

    // Right sweep: nearest strictly smaller element on the right.
    top = 0;
    for (int i = n; i >= 1; --i) {
        while (top > 0 && a[stk[top]] >= a[i]) --top;
        R[i] = (top > 0) ? stk[top] : n + 1;
        stk[++top] = i;
    }

    // Take the best window; the product needs 64 bits (3e5 * 1e9 = 3e14).
    long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        long long span = (long long)R[i] - (long long)L[i] - 1;
        long long cand = span * (long long)a[i];
        if (cand > ans) ans = cand;
    }
    printf("%lld\n", ans);
    return 0;
}
