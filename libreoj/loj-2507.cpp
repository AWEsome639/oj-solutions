// LOJ 2507 "CEOI 2011 Matching"
// Given a permutation p of 1..n and a sequence h of m distinct integers,
// find every length-n window of h whose relative order equals p.
//
// Reduction:
//   The statement says: after sorting the window increasingly we get
//   (a_{p1}, a_{p2}, ..., a_{pn}). Hence the element at position p_k has
//   rank k (rank 1 = smallest). Store q[pos] = rank of position pos:
//       q[p[k]-1] = k   for k = 1..n.
//   A window matches iff for every position j its rank equals q[j].
//
// Order preserving matching (KMP variant):
//   For each pattern position j precompute
//     predOff[j] = j - (position of the largest value < q[j] among q[0..j-1])
//     succOff[j] = j - (position of the smallest value > q[j] among q[0..j-1])
//   or -1 when no such value exists.
//   Claim: assume text[t-j..t-1] has the same relative order as q[0..j-1].
//   Then text[t] may extend the match to length j+1 iff
//       (predOff[j] < 0 or text[t] > text[t-predOff[j]]) and
//       (succOff[j] < 0 or text[t] < text[t-succOff[j]]).
//   Proof: by the induction hypothesis the relative order of the previous j
//   text elements equals that of q[0..j-1]. The largest previous value below
//   q[j] is exactly the predecessor of q[j] by value, and every previous
//   value below q[j] is below that predecessor. So "text[t] > text[t-pred]"
//   is equivalent to "text[t] is greater than all previous elements whose
//   q-value is below q[j]". The successor condition is symmetric. Therefore
//   exactly rank(q[j])-1 previous elements are smaller than text[t], i.e.
//   the new element has rank q[j]. Conversely a matching rank implies both
//   inequalities. This also shows transitivity (borders of relative order
//   are valid borders), so ordinary KMP with this predicate is correct.
//
// Computing the offsets in O(n):
//   Process j = n-1 down to 0. Keep a doubly linked list of the values
//   {q[0],...,q[j]} sorted by value. Initially it is 1..n. The list
//   neighbours of q[j] are exactly the value-predecessor and
//   value-successor of q[j] inside q[0..j-1]; after reading them delete
//   q[j]. Position of a value v is posOfValue[v].
//
// Complexity: O(n + m) time, O(n + m) memory.

#include <cstdio>

static const int MAXN = 1000005;

static int q[MAXN];        // q[pos] = rank of the element at pos
static int aux[MAXN];      // posOfValue[] first, then the KMP prefix function
static int predOff[MAXN];  // offset to the value-predecessor (or -1)
static int succOff[MAXN];  // offset to the value-successor (or -1)
static int prv[MAXN];      // doubly linked list over values: previous value
static int nxt[MAXN];      // doubly linked list over values: next value
static int h[MAXN];        // the text
static int ans[MAXN];      // match start positions

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (int)(unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline bool matchSelf(int j, int t) {
    int d = predOff[j];
    if (d >= 0 && q[t] <= q[t - d]) return false;
    d = succOff[j];
    if (d >= 0 && q[t] >= q[t - d]) return false;
    return true;
}

static inline bool matchText(int j, int t) {
    int d = predOff[j];
    if (d >= 0 && h[t] <= h[t - d]) return false;
    d = succOff[j];
    if (d >= 0 && h[t] >= h[t - d]) return false;
    return true;
}

int main() {
    int n = readInt();
    int m = readInt();
    if (n <= 0 || m <= 0) return 0;

    for (int k = 1; k <= n; k++) {
        int pos = readInt();
        q[pos - 1] = k;
        aux[k] = pos - 1;      // posOfValue[k] = pos-1
    }

    // Build the sorted doubly linked list of values 1..n.
    prv[0] = -1;
    nxt[0] = 1;
    for (int v = 1; v <= n; v++) { prv[v] = v - 1; nxt[v] = v + 1; }
    nxt[n + 1] = n + 2;
    prv[n + 1] = n;

    for (int j = n - 1; j >= 0; j--) {
        int v = q[j];
        int a = prv[v];
        int b = nxt[v];
        predOff[j] = (a == 0) ? -1 : (j - aux[a]);
        succOff[j] = (b == n + 1) ? -1 : (j - aux[b]);
        nxt[a] = b;
        prv[b] = a;
    }

    // KMP prefix function of the pattern under the order-preserving predicate.
    aux[0] = 0;
    for (int i = 1; i < n; i++) {
        int j = aux[i - 1];
        while (j > 0 && !matchSelf(j, i)) j = aux[j - 1];
        if (matchSelf(j, i)) j++;
        aux[i] = j;
    }

    // Scan the text.
    int j = 0;
    int cnt = 0;
    for (int t = 0; t < m; t++) {
        h[t] = readInt();
        while (j > 0 && !matchText(j, t)) j = aux[j - 1];
        if (matchText(j, t)) j++;
        if (j == n) {
            ans[cnt++] = t - n + 2;   // 1-based start
            j = aux[j - 1];
        }
    }

    printf("%d\n", cnt);
    for (int i = 0; i < cnt; i++) {
        if (i) putchar(' ');
        printf("%d", ans[i]);
    }
    putchar('\n');
    return 0;
}
