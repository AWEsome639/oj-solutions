// LOJ 6192 - "City Network" (Meituan CodeM finals)
//
// Tree rooted at 1; city x sells a jewel of value a[x].  Query (u,v,c):
// v is an ancestor of u (v lies on the u -> root path).  Walk u -> v;
// buy at x iff a[x] is strictly greater than every jewel currently held.
// Count purchases per query.
//
// Derivation (also the correctness argument):
//   Let pref(x) be the maximum value seen so far.  Buying at x means
//   a[x] > pref, and then pref becomes a[x].  Hence bought nodes have
//   strictly increasing values and are exactly the strict prefix maxima
//   of the visited path (with initial value c).
//   Define nxt[x] = nearest ancestor of x with value > a[x] (0 if none).
//   The chain x, nxt[x], nxt[nxt[x]], ... is strictly increasing in value
//   and strictly decreasing in depth.  Claim: for a walk starting at u
//   with initial value c, the bought nodes are exactly
//   { chain nodes of u with value > c and depth >= dep[v] }.
//   Reason: let t be the first value on the u->v path exceeding c.  All
//   nodes below t have value <= a[t'] <= c by the minimality of the
//   nearest-greater step, so t is also the first chain node whose value
//   exceeds c; afterwards the walk repeats the same argument from each
//   bought node.  All chain ancestors with depth >= dep[v] lie on the path.
//   Along the chain values increase upward, so among chain nodes with
//   depth >= dep[v] the ones with value <= c form a prefix of length B and
//   the total is A; answer = A - min(A,B) = max(0, A-B).
//
//   nxt[x]: binary lifting on the original tree, where blk[k][x] is the
//   maximum a[] over the 2^k proper ancestors of x starting at par[x].
//   Jump up while that block maximum is <= a[x]; the parent of the final
//   cur is the first ancestor whose value exceeds a[x].  O(log n) per node.
//
//   Query: two descending binary-lifting walks on the chain table
//   ch[k][x] (2^k-th chain ancestor), O(log n) each.
//
// Complexity: O((n+q) log n) time, O(n log n) memory (LG=17 covers n<=1e5).
// Pure ASCII source; standard stdin/stdout (judgeInfo.fileIo is empty).

#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static const int LG = 17;              // 2^17 = 131072 > 1e5

static int n, q;
static int a[MAXN];

static int headE[MAXN], nxtE[MAXN << 1], toE[MAXN << 1], ecnt;

static int par[MAXN], dep[MAXN], ordv[MAXN];
static int up0[MAXN];                  // nearest strict-greater ancestor

static int anc[LG + 1][MAXN];          // 2^k-th ancestor
static int blk[LG + 1][MAXN];          // max a[] over 2^k proper ancestors (from par[.] up)
static int ch[LG + 1][MAXN];           // 2^k-th node on the strict-greater chain

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static int readInt() {
    int x = 0;
    bool got = false;
    for (;;) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return got ? x : -1;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') {
            if (got) return x;
            ++ipos;
        } else {
            got = true;
            x = x * 10 + (c - '0');
            ++ipos;
        }
    }
}

static char obuf[1 << 20];
static int opos = 0;

static void putInt(int x) {
    if (opos > (int)sizeof(obuf) - 16) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    n = readInt();
    q = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    for (int i = 1; i < n; ++i) {
        int x = readInt(), y = readInt();
        ++ecnt; toE[ecnt] = y; nxtE[ecnt] = headE[x]; headE[x] = ecnt;
        ++ecnt; toE[ecnt] = x; nxtE[ecnt] = headE[y]; headE[y] = ecnt;
    }

    // ---- BFS from root 1: parent and depth ----
    int qh = 0, qt = 0;
    ordv[qt++] = 1;
    par[1] = 0;
    dep[1] = 0;
    while (qh < qt) {
        int u = ordv[qh++];
        for (int e = headE[u]; e; e = nxtE[e]) {
            int v = toE[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            ordv[qt++] = v;
        }
    }

    // ---- lifting tables on the original tree ----
    for (int u = 1; u <= n; ++u) {
        anc[0][u] = par[u];
        blk[0][u] = par[u] ? a[par[u]] : 0;
    }
    for (int k = 1; k <= LG; ++k) {
        for (int u = 1; u <= n; ++u) {
            int mid = anc[k - 1][u];
            anc[k][u] = anc[k - 1][mid];
            int b1 = blk[k - 1][u];
            int b2 = blk[k - 1][mid];
            blk[k][u] = b1 > b2 ? b1 : b2;
        }
        anc[k][0] = 0;
        blk[k][0] = 0;
    }

    // ---- nxt[x]: jump up over blocks whose maximum is <= a[x] ----
    for (int u = 1; u <= n; ++u) {
        int cur = u;
        int au = a[u];
        for (int k = LG; k >= 0; --k) {
            int nx = anc[k][cur];
            if (nx && blk[k][cur] <= au) cur = nx;
        }
        up0[u] = par[cur];             // first ancestor with value > a[u], or 0
    }

    // ---- chain table ----
    for (int u = 1; u <= n; ++u) ch[0][u] = up0[u];
    for (int k = 1; k <= LG; ++k) {
        for (int u = 1; u <= n; ++u) ch[k][u] = ch[k - 1][ch[k - 1][u]];
        ch[k][0] = 0;
    }

    // ---- answer queries ----
    for (int qi = 0; qi < q; ++qi) {
        int u = readInt();
        int v = readInt();
        int c = readInt();
        int dv = dep[v];

        // A: chain nodes of u with depth >= dep[v]
        int A = 1;
        int cur = u;
        for (int k = LG; k >= 0; --k) {
            int nx = ch[k][cur];
            if (nx && dep[nx] >= dv) {
                cur = nx;
                A += 1 << k;
            }
        }

        // B: chain nodes of u with value <= c (a prefix of the chain)
        int B = 0;
        if (a[u] <= c) {
            B = 1;
            cur = u;
            for (int k = LG; k >= 0; --k) {
                int nx = ch[k][cur];
                if (nx && a[nx] <= c) {
                    cur = nx;
                    B += 1 << k;
                }
            }
        }

        putInt(A > B ? A - B : 0);
    }

    if (opos > 0) fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
