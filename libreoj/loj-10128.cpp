// LibreOJ 10128 - "Book 4.3 Exercise 2" / Hua Shen travels the countries
// Original problem: BZOJ 3211
//
// Statement (short): array a[1..n], m operations:
//   x=1 l r : print sum(a[l..r])
//   x=2 l r : for every i in [l,r], a[i] <- floor(sqrt(a[i]))
// Limits: n <= 1e5, m <= 2e5, 0 <= a[i] <= 1e9, TL 1000 ms, ML 512 MiB.
//
// ------------------------- derivation / proof -------------------------
// Fact 1. For every integer x >= 2, floor(sqrt(x)) < x.  Hence an element
//         strictly decreases every time it is touched by a type-2 operation
//         while it is still >= 2, and stops changing as soon as it is <= 1.
// Fact 2. For x <= 1e9 the chain is tiny (all values below are exact floors):
//         1e9 -> 31622 -> 177 -> 13 -> 3 -> 1,
//         i.e. at most 5 type-2 touches can ever change one element.
//         (The whole chain is verified by brute force during testing: every
//         x in [0,1e9] needs <= 5 steps, and 1e9 itself needs exactly 5.)
// Fact 3. Therefore the total number of element changes over the whole run
//         is at most 5n.  A segment tree that stores (sum, max) and, for a
//         range sqrt, cuts off any node with max <= 1, does work
//         O(log n) per changed element path plus O(log n) boundary nodes
//         per operation.  Total time O((n + m) log n) amortized,
//         memory O(n).  (Worst case with n=1e5, m=2e5 is ~15M node visits.)
//
// isqrt: floating sqrt (double, exact for values <= 1e9 in the sense that
//        the rounded result is within 1 ulp) followed by an exact integer
//        fix-up loop, so no floating-point error can leak into the answer.
//        This is the same "sqrt + floor" that the statement recommends.
//
// No clamp, no modular arithmetic, no bit shifts by >= 32.
// Answer per query is a 64-bit integer: sum <= 1e5 * 1e9 = 1e14.
// ----------------------------------------------------------------------

#include <cstdio>
#include <cmath>

static const int MAXN = 100000 + 5;
static int n;
static long long a[MAXN];
static long long segSum[4 * MAXN];
static long long segMax[4 * MAXN];

// exact floor(sqrt(x)) for 0 <= x <= 1e9 (actually safe up to 1e15)
static inline long long isqrtLL(long long x) {
    if (x <= 0) return 0;
    long long r = (long long)sqrt((double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

static void build(int p, int l, int r) {
    if (l == r) {
        segSum[p] = a[l];
        segMax[p] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    segSum[p] = segSum[p << 1] + segSum[p << 1 | 1];
    segMax[p] = segMax[p << 1] > segMax[p << 1 | 1] ? segMax[p << 1]
                                                    : segMax[p << 1 | 1];
}

// apply floor(sqrt(.)) on [ql,qr]; nodes with max <= 1 are no-ops
static void rangeSqrt(int p, int l, int r, int ql, int qr) {
    if (segMax[p] <= 1) return;
    if (l == r) {
        long long v = isqrtLL(segMax[p]);
        segMax[p] = v;
        segSum[p] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeSqrt(p << 1, l, mid, ql, qr);
    if (qr > mid) rangeSqrt(p << 1 | 1, mid + 1, r, ql, qr);
    segSum[p] = segSum[p << 1] + segSum[p << 1 | 1];
    segMax[p] = segMax[p << 1] > segMax[p << 1 | 1] ? segMax[p << 1]
                                                    : segMax[p << 1 | 1];
}

static long long rangeSum(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[p];
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += rangeSum(p << 1, l, mid, ql, qr);
    if (qr > mid) res += rangeSum(p << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

// ------------------------------ fast IO ------------------------------
static char inBuf[1 << 20];
static int inPos = 0, inLen = 0;

static inline int readChar() {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return inBuf[inPos++];
}

static bool readInt(long long &out) {
    int c = readChar();
    while (c >= 0 && (c < '0' || c > '9') && c != '-') c = readChar();
    if (c < 0) return false;
    long long sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = readChar();
    }
    out = v * sign;
    return true;
}

int main() {
    long long t;
    if (!readInt(t)) return 0;
    n = (int)t;
    for (int i = 1; i <= n; ++i) {
        long long v;
        readInt(v);
        a[i] = v;
    }
    build(1, 1, n);

    long long mq;
    readInt(mq);
    int m = (int)mq;

    char outBuf[1 << 20];
    int outLen = 0;

    for (int k = 0; k < m; ++k) {
        long long x, l, r;
        readInt(x); readInt(l); readInt(r);
        if (x == 1) {
            long long ans = rangeSum(1, 1, n, (int)l, (int)r);
            char tmp[28];
            int len = 0;
            if (ans == 0) {
                tmp[len++] = '0';
            } else {
                while (ans > 0) {
                    tmp[len++] = (char)('0' + (int)(ans % 10));
                    ans /= 10;
                }
            }
            if (outLen + len + 1 > (int)sizeof(outBuf)) {
                fwrite(outBuf, 1, outLen, stdout);
                outLen = 0;
            }
            for (int i = len - 1; i >= 0; --i) outBuf[outLen++] = tmp[i];
            outBuf[outLen++] = '\n';
        } else {
            rangeSqrt(1, 1, n, (int)l, (int)r);
        }
    }
    if (outLen > 0) fwrite(outBuf, 1, outLen, stdout);
    return 0;
}
