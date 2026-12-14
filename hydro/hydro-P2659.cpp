// Hydro /p/luogu-P2659 -- "Beautiful Sequence" (Luogu P2659)
//
// Problem
// -------
// For an interval [l, r] define its beauty as
//     (r - l + 1) * min(a[l..r]).
// Find the maximum beauty over all intervals of the given sequence.
//
// Limits: n <= 2e6, 0 <= a[i] <= 2e6, 1 s, 125 MiB.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Fix an index i and let
//     L[i] = nearest j < i with a[j] < a[i]   (0 if none),
//     R[i] = nearest j > i with a[j] < a[i]   (n + 1 if none).
// By definition every element of (L[i], R[i]) is >= a[i]; otherwise the
// nearest strictly smaller element would be closer.  Since i itself lies in
// that open interval, the interval
//     [L[i] + 1, R[i] - 1]
// has minimum exactly a[i] and length R[i] - L[i] - 1, so its beauty is
//     a[i] * (R[i] - L[i] - 1).                                 (1)
//
// Why the maximum over (1) is the answer:
//   * Every interval in (1) is a legal interval whose minimum is a[i], so no
//     candidate exceeds the true optimum.
//   * Take any optimal interval [l, r] and an index i in it that attains its
//     minimum m.  No element strictly smaller than m lies in [l, r], hence
//     L[i] < l and R[i] > r.  The maximal span of i therefore contains
//     [l, r], its length is at least r - l + 1, and its beauty is at least
//     the optimum.  So some candidate reaches the optimum.
// Equal values are harmless.  We use strict "<" on both sides, so equal
// elements stay inside the span and a[i] is still a minimum of it.
//
// Computing L and R in O(n):
//   * Scan left to right with a stack of indices whose values are
//     non-decreasing.  While the top value is >= a[i], that top can never be
//     the nearest strictly smaller element of i or of any later position
//     (a[i] is at least as close and no larger), so pop it.  The remaining
//     top is L[i].
//   * Scan right to left with the same rule to obtain R[i].
//
// The answer may be as large as 2e6 * 2e6 = 4e12, so the product and the
// answer use 64-bit integers.  Time O(n), memory O(n): three int arrays of
// size about 2e6, roughly 24 MB.
// ---------------------------------------------------------------------------

#include <cstdio>

static const int MAXN = 2000000 + 5;

static int a[MAXN];
static int leftSmaller[MAXN];
static int stk[MAXN];

// Fast input: fread in chunks and parse non-negative integers.  The statement
// explicitly warns that a fast reader may be needed for n up to 2e6.
static char ibuf[1 << 20];
static int ipos = 0;
static int isize = 0;

static inline int nextChar() {
    if (ipos == isize) {
        isize = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (isize <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = nextChar();
    while (c != -1 && (c < '0' || c > '9')) c = nextChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = nextChar();
    }
    return x;
}

int main() {
    int n = readInt();
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    // Nearest strictly smaller element on the left.
    int top = 0;
    for (int i = 1; i <= n; ++i) {
        while (top > 0 && a[stk[top]] >= a[i]) --top;
        leftSmaller[i] = (top > 0) ? stk[top] : 0;
        stk[++top] = i;
    }

    // Nearest strictly smaller element on the right, and evaluate (1).
    long long answer = 0;
    top = 0;
    for (int i = n; i >= 1; --i) {
        while (top > 0 && a[stk[top]] >= a[i]) --top;
        int rightSmaller = (top > 0) ? stk[top] : (n + 1);
        long long length = (long long)rightSmaller - leftSmaller[i] - 1;
        long long beauty = (long long)a[i] * length;
        if (beauty > answer) answer = beauty;
        stk[++top] = i;
    }

    printf("%lld\n", answer);
    return 0;
}
