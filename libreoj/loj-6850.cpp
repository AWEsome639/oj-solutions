// LibreOJ #6850 "Zui Da Yi Huo He" (Maximum XOR Sum)
// displayId 6850, API id 42300, time 3000 ms, memory 1024 MiB.
//
// Problem: a non-negative integer sequence A has initial length n and grows.
//   A x     : append x to the end, length becomes n+1.
//   Q l r x : choose p with l <= p <= r maximizing
//             A[p] ^ A[p+1] ^ ... ^ A[n] ^ x, where n is the CURRENT length.
// Output the maximum for every query.
// Limits: n, m <= 3e5, 0 <= A[i] <= 1e7.
//
// ---------------------------------------------------------------------------
// Algorithm: prefix XOR + PERSISTENT binary trie, O(31) per operation.
// ---------------------------------------------------------------------------
//
// Reduction.  Let s[0] = 0 and s[i] = A[1] ^ ... ^ A[i] for i >= 1.  Then
//   A[p] ^ A[p+1] ^ ... ^ A[n] = s[n] ^ s[p-1]      (prefix XOR telescoping),
// so a query Q(l,r,x) asks for
//   max over p in [l,r] of  (s[n] ^ x) ^ s[p-1],
// i.e. a maximum-XOR query with key q = s[n] ^ x against the values
// s[l-1], s[l-2], ..., s[r-1] (a contiguous range of prefix XORs).
//
// Range-restricted trie.  Insert the prefix XORs in order into a binary trie.
// Keep every version: root[k] is the trie of {s[0], ..., s[k-1]} (root[0] is
// the empty trie).  With cnt[v] = number of inserted values in the subtree of
// node v, the trie of {s[l-1], ..., s[r-1]} is represented by the pair of
// versions (root[r], root[l-1]): a child c exists in the range iff
// cnt[child(root[r],c)] - cnt[child(root[l-1],c)] > 0.  Every insertion adds
// one node per level, so version k+1 differs from version k only on the
// root-to-leaf path of s[k].
//
// Greedy maximization.  For q = s[n] ^ x, walk the trie from bit 30 down to 0.
// At bit b, if the range contains a value whose bit is 1 - ((q >> b) & 1),
// taking it makes the b-th bit of the XOR equal 1; every other choice makes it
// 0.  Since bit b outweighs all lower bits combined, that choice is forced for
// an optimal answer, and the other branch is used only when it is empty.  The
// accumulated XOR bits are exactly the maximum.
//
// Appending.  On A x: ++n; s[n] = s[n-1] ^ x; root[n+1] = insert(root[n],
// s[n]).  This makes root[k] = trie of s[0..k-1] stay true by induction.
//
// Proof of the index shift.  For a query on [l,r] the needed prefix indices are
// p-1 with p in [l,r], i.e. [l-1, r-1].  The trie of s[0..r-1] is root[r] and
// the trie of s[0..l-2] is root[l-1] (empty when l = 1, since root[0] = 0).
// Subtracting counts leaves exactly s[l-1..r-1].
//
// Bit width.  Values are < 2^24 by the statement, but the query key x is only
// bounded by the original problem's 1e7; 31 bits (30..0) are used so any
// 32-bit non-negative input is handled without a silent clamp.  The answer is
// a XOR of non-negative values below 2^31, so int is sufficient.
//
// Complexity: O((n + inserted + m) * 31) time -- at most (6e5 + 1) * 32 trie
// nodes, 230 MB of static arrays (limit 1024 MiB) -- and O(1) extra memory per
// operation.  No recursion; nothing can overflow (all values < 2^31).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXE = 600005;              // n + number of A-operations + 1
static const int LOGB = 31;                  // bits 30 .. 0
static const int MAXNODE = MAXE * (LOGB + 1) + 8;

static int ch[MAXNODE][2];
static int cnt[MAXNODE];
static int tot = 0;                          // node 0 is the null node

static int rootv[MAXE];                      // rootv[k] = trie of s[0..k-1]
static int s[MAXE];

// Insert val into the trie pre; return the new root (pre may be 0 = empty).
static int insert(int pre, int val) {
    int rt = ++tot;
    ch[rt][0] = ch[pre][0];
    ch[rt][1] = ch[pre][1];
    cnt[rt] = cnt[pre] + 1;
    int cur = rt;
    for (int b = LOGB - 1; b >= 0; --b) {
        int c = (val >> b) & 1;
        int old = ch[pre][c];
        int son = ++tot;
        ch[son][0] = ch[old][0];
        ch[son][1] = ch[old][1];
        cnt[son] = cnt[old] + 1;
        ch[cur][c] = son;
        cur = son;
        pre = old;
    }
    return rt;
}

// Max over values of version hi minus version lo of (value ^ q).
static int query(int hi, int lo, int q) {
    int ans = 0;
    for (int b = LOGB - 1; b >= 0; --b) {
        int qb = (q >> b) & 1;
        int c = qb ^ 1;                      // the bit we want in the value
        int h = ch[hi][c];
        int l = ch[lo][c];
        if (cnt[h] - cnt[l] > 0) {
            ans |= (1 << b);
            hi = h;
            lo = l;
        } else {                             // only the equal-bit branch exists
            c = qb;
            hi = ch[hi][c];
            lo = ch[lo][c];
        }
    }
    return ans;
}

// ---- fast input ----
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static inline int readOp() {
    int c = gc();
    while (c != -1 && c != 'A' && c != 'Q') c = gc();
    return c;
}

int main() {
    int n = readInt();
    int m = readInt();
    if (n < 0) return 0;                     // empty input

    s[0] = 0;
    rootv[0] = 0;                            // empty trie
    rootv[1] = insert(0, 0);                 // s[0] = 0
    for (int i = 1; i <= n; ++i) {
        int v = readInt();
        s[i] = s[i - 1] ^ v;
        rootv[i + 1] = insert(rootv[i], s[i]);
    }

    for (int k = 0; k < m; ++k) {
        int op = readOp();
        if (op == 'A') {
            int v = readInt();
            ++n;
            s[n] = s[n - 1] ^ v;
            rootv[n + 1] = insert(rootv[n], s[n]);
        } else {                             // 'Q'
            int l = readInt();
            int r = readInt();
            int x = readInt();
            int q = s[n] ^ x;
            int ans = query(rootv[r], rootv[l - 1], q);
            printf("%d\n", ans);
        }
    }
    return 0;
}
