// BZOJ P3261 / Hydro 2811 -- Maximum XOR Sum
// Persistent radix-8 (3 bits per level) trie over prefix xors.
//
//   s[0] = 0,  s[i] = a[1] ^ ... ^ a[i]
//   a[p] ^ ... ^ a[N] ^ x = s[N] ^ s[p-1] ^ x
//   so a query (l, r, x) asks for  max { s[j] ^ (s[N] ^ x) : l-1 <= j <= r-1 }.
//
// Persistence: version i holds s[0..i].  Each insert allocates exactly NPB
// nodes (one root plus one node per level), so node id encodes the insert
// time: ids ((t-1)*NPB, t*NPB] come from insert t.  The largest prefix index
// stored in a node's subtree is (creation time - 1); therefore a child with
// id c still has to be copied.  Existence of a candidate j >= L inside a
// child's subtree is just  c > L*NPB, no counts are stored.
//
// Values are <= 10^7 < 2^24, so 8 chunks of 3 bits cover the whole range.
#include <cstdio>
#include <cstring>

static const int RAD = 8;            // children per node
static const int NCHUNK = 8;         // 8 * 3 = 24 bits
static const int NPB = NCHUNK + 1;   // nodes allocated per insert

static int *ch;                      // RAD ints per node; node 0 is the null node
static int tot;
static int *s;                       // s[0..n]
static int *root;                    // root[i] = version holding s[0..i]

static char obuf[1 << 21];
static int olen = 0;

static inline void putInt(int v) {
    char t[12];
    int k = 0;
    if (v == 0) t[k++] = '0';
    while (v > 0) { t[k++] = (char)('0' + v % 10); v /= 10; }
    while (k > 0) obuf[olen++] = t[--k];
    obuf[olen++] = '\n';
    if (olen >= (1 << 21) - 16) { fwrite(obuf, 1, olen, stdout); olen = 0; }
}

// Insert val as insert number t (1-based); prev is the previous version root.
static int insertVal(int prev, int val, int t) {
    tot = (t - 1) * NPB;
    int cur = ++tot;                       // root of the new version
    int *cn = ch + cur * RAD;
    const int *co = ch + prev * RAD;
    for (int i = 0; i < RAD; ++i) cn[i] = co[i];
    int pn = cur, po = prev;
    for (int k = NCHUNK - 1; k >= 0; --k) {
        int q = (val >> (3 * k)) & (RAD - 1);
        int oldChild = ch[po * RAD + q];
        int nn = ++tot;
        int *dn = ch + nn * RAD;
        const int *dc = ch + oldChild * RAD;
        for (int i = 0; i < RAD; ++i) dn[i] = dc[i];
        ch[pn * RAD + q] = nn;
        pn = nn;
        po = oldChild;
    }
    return cur;
}

// Max of val ^ s[j] over j in [L, version end] of version ur.
static int queryMax(int ur, int L, int val) {
    int u = ur, ans = 0;
    const int lim = L * NPB;
    for (int k = NCHUNK - 1; k >= 0; --k) {
        int q = (val >> (3 * k)) & (RAD - 1);
        const int *base = ch + u * RAD;
        int best = -1;
        // Try chunks in decreasing xor value: q^7, q^6, ..., q^0.
        for (int d = RAD - 1; d >= 0; --d) {
            int c = base[q ^ d];
            if (c > lim) { best = d; u = c; break; }
        }
        if (best < 0) break;               // cannot happen for a non-empty range
        ans |= best << (3 * k);
    }
    return ans;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int maxIns = n + m + 2;                // n+1 initial prefixes + one per A
    ch = new int[(long long)maxIns * NPB * RAD];
    for (int i = 0; i < RAD; ++i) ch[i] = 0;
    tot = 0;

    s = new int[n + m + 5];
    root = new int[n + m + 5];

    s[0] = 0;
    root[0] = insertVal(0, s[0], 1);
    int cur = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        scanf("%d", &a);
        cur ^= a;
        s[i] = cur;
        root[i] = insertVal(root[i - 1], s[i], i + 1);
    }

    char op[4];
    for (int k = 0; k < m; ++k) {
        scanf("%s", op);
        if (op[0] == 'A') {
            int x;
            scanf("%d", &x);
            ++n;
            s[n] = s[n - 1] ^ x;
            root[n] = insertVal(root[n - 1], s[n], n + 1);
        } else {
            int l, r, x;
            scanf("%d %d %d", &l, &r, &x);
            int v = s[n] ^ x;
            putInt(queryMax(root[r - 1], l - 1, v));
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
