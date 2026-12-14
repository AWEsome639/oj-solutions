// Hydro luogu-P5648 -- Mivik's Divine Power
// Statement: given a[1..n]; each query (l,q) with R = l+q-1 asks for
//     sum_{i=l..R} max(a[l..i])
// Queries are forced online:
//     l = 1 + ((u xor lastans) mod n)
//     q = 1 + ((v xor (lastans+1)) mod (n-l+1))
// lastans starts at 0; every answer is at most n * max(a) <= 5e5 * 1e9
// = 5e14, so 64-bit integers are mandatory for lastans and xor decoding.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Notation: nxt[i] = smallest j > i with a[j] > a[i], or n+1 if none.
//
// Claim 1 (running maximum is a step function).
// For a fixed left end l, p_0 = l, p_{k+1} = nxt[p_k]; then
//     max(a[l..i]) = a[p_k]     for every i in [p_k, p_{k+1}-1].
// Proof: by definition of nxt, every index strictly between p_k and p_{k+1}
// has value <= a[p_k] (the first greater one would otherwise come earlier),
// while a[p_{k+1}] > a[p_k] strictly raises the maximum. Hence the chain
// values are strictly increasing and each covers the segment up to the next.
//
// Claim 2 (suffix sums telescope).
//     S[i] = sum_{k=i..n} max(a[i..k]),   S[n+1] = 0.
// The first segment [i, nxt[i]-1] contributes a[i] * (nxt[i]-i), and the rest
// is exactly S[nxt[i]], so
//     S[i] = S[nxt[i]] + a[i] * (nxt[i] - i).                        (1)
// Since nxt[i] > i, one backward pass computes all S.
// For any chain node p of l and any k >= p we have a[p] = max(a[l..p]), so
// max(a[l..k]) = max(a[p..k]) for all k >= p, which gives
//     sum_{k=l..p-1} max(a[l..k]) = S[l] - S[p].                     (2)
//
// Claim 3 (which chain node matters).
// Let p be the LAST chain node with p <= R. Then no element greater than
// a[p] exists in (p, R], so max(a[l..i]) = a[p] for i in [p, R], while (2)
// covers i in [l, p-1]. Therefore
//     answer = S[l] - S[p] + a[p] * (R - p + 1).                     (3)
// Claim 4 (p has a closed form). p = the LEFTMOST position of the maximum
// of a[l..R].
//  - Chain node p has a[p] = max(a[l..p]) >= max(a[l..R]) because every
//    element up to R after p is <= a[p]; and all indices before p have
//    value <= the previous (strictly smaller) chain node, so p is the first
//    occurrence of that maximum.
//  - Conversely, let t be the leftmost maximum of a[l..R]. Any chain node
//    p_k < t has a[p_k] < a[t], so nxt[p_k] <= t; the chain cannot jump over
//    t and must reach it, and nxt[t] = first value > a[t] > R.
// Hence p = leftmost argmax over [l, R], obtained by a sparse table on
// "value maximum, ties resolved to the smaller index" in O(1) per query.
//
// Complexity:
//   * nxt: monotone stack, O(n).
//   * S: one backward pass, O(n).
//   * sparse table: O(n log n) build, O(1) query; the table stores indices.
//   * total O(n log n + t) time, O(n log n) memory (~38 MB for the table).
// The equivalent binary-lifting-on-nxt formulation is also O(log n) per
// query; this RMQ form has been cross-checked against it and is faster.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>

static const int MAXN = 500005;
static const int LOGN = 19;   // 2^18 = 262144 <= 5e5 < 2^19, rows 0..18

static int a[MAXN];
static int nxtPos[MAXN];          // first strictly greater position
static int stk[MAXN];             // monotone stack for nxt
static long long sufSum[MAXN];    // S[i] from Claim 2
static int st[LOGN][MAXN];        // st[k][i]: leftmost argmax of a[i..i+2^k-1]
static unsigned char lg2[MAXN];   // floor(log2)

// ---- fast input -----------------------------------------------------------
static char inBuf[1 << 20];
static int inLen = 0, inPos = 0;

static inline int gc() {
    if (inPos >= inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline unsigned long long readU() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10ULL + (unsigned)(c - '0'); c = gc(); }
    return x;
}

// ---- buffered output ------------------------------------------------------
static char outBuf[1 << 23];
static int outLen = 0;

static inline void writeLL(long long x) {
    if (outLen > (1 << 23) - 32) { fwrite(outBuf, 1, (size_t)outLen, stdout); outLen = 0; }
    char tmp[24];
    int c = 0;
    if (x == 0) tmp[c++] = '0';
    while (x > 0) { tmp[c++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (c > 0) outBuf[outLen++] = tmp[--c];
    outBuf[outLen++] = '\n';
}

int main() {
    int n = (int)readU();
    int t = (int)readU();
    for (int i = 1; i <= n; ++i) a[i] = (int)readU();

    // nxt[i] = first j > i with a[j] > a[i] (n+1 if none).
    // Scanning right to left, indices with a[.] <= a[i] can never answer i or
    // anything further left, so they are popped. Equal values are popped too:
    // an equal value never raises the maximum, we need STRICTLY greater.
    int top = 0;
    for (int i = n; i >= 1; --i) {
        while (top > 0 && a[stk[top]] <= a[i]) --top;
        nxtPos[i] = (top > 0) ? stk[top] : (n + 1);
        stk[++top] = i;
    }

    // S[i] = S[nxt[i]] + a[i] * (nxt[i] - i); nxt[i] > i, one backward pass.
    sufSum[n + 1] = 0;
    for (int i = n; i >= 1; --i)
        sufSum[i] = sufSum[nxtPos[i]] + 1LL * a[i] * (long long)(nxtPos[i] - i);

    // Sparse table of the leftmost argmax.
    for (int i = 1; i <= n; ++i) st[0][i] = i;
    lg2[1] = 0;
    for (int i = 2; i <= n; ++i) lg2[i] = (unsigned char)(lg2[i >> 1] + 1);
    for (int k = 1; k < LOGN; ++k) {
        int half = 1 << (k - 1), len = 1 << k;
        if (len > n) break;
        for (int i = 1; i + len - 1 <= n; ++i) {
            int x = st[k - 1][i], y = st[k - 1][i + half];
            st[k][i] = (a[x] >= a[y]) ? x : y;   // tie -> left (first) maximum
        }
    }

    unsigned long long lastans = 0;
    for (int qi = 0; qi < t; ++qi) {
        unsigned long long u = readU();
        unsigned long long v = readU();

        int l = (int)(1ULL + (u ^ lastans) % (unsigned long long)n);
        int maxLen = n - l + 1;                     // q ranges over [1, maxLen]
        int q = (int)(1ULL + ((v ^ (lastans + 1ULL)) % (unsigned long long)maxLen));
        int R = l + q - 1;

        // p = leftmost position of max(a[l..R]) via two overlapping blocks.
        int k = lg2[R - l + 1];
        int x = st[k][l], y = st[k][R - (1 << k) + 1];
        int p = (a[x] >= a[y]) ? x : y;

        long long ans = (sufSum[l] - sufSum[p])
                      + 1LL * a[p] * (long long)(R - p + 1);
        lastans = (unsigned long long)ans;
        writeLL(ans);
    }
    fwrite(outBuf, 1, (size_t)outLen, stdout);
    return 0;
}
