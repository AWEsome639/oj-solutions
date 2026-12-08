// LOJ 510 (LibreOJ NOI Round #1) "Memories Outside the North Gate"
//
// Task: print exactly what LCA's buggy K-ary Fenwick tree prints.
//   add(x,v):  while x<=n: s[x]^=v; x += lowbit(x)
//   query(x):  ans=0; while x>0: ans^=s[x]; x -= lowbit(x)
// where lowbit(x) is the VALUE of the lowest nonzero base-K digit
// (e.g. lowbit(230_5) = 30_5 = 15).
//
// Write x = K^i * (q*K + d), 1 <= d < K.  Then lowbit(x) = d*K^i and one
// add step maps d -> 2d mod K; when 2d >= K a carry adds 1 to q, and when
// the new digit is 0 the lowbit POSITION i grows.
//
//   * "bad" digit (v2(d) < v2(K)): the 2-adic valuation of the digit grows
//     until a carry-out, at most O(log2 K) steps, and the position i grows
//     at most O(log_K n) times.  Direct simulation is O(log n) steps.
//   * "good" digit (v2(d) >= v2(K)): d never becomes 0; d moves on a cycle
//     of d -> 2d mod K and one full lap adds pj carries to q.  All values
//     reached from x form one chain indexed by the step count ("trip").
//     Doubling tables (next digit + carry count) give x's chain head and
//     its 1-based trip in O(log K).  An add starting at trip t xors v on
//     every chain position >= t (suffix XOR); a query reads one position.
//     Sparse Fenwick over trip, keyed by the chain value x, does both in
//     O(log n).
//
// Complexity: O(K log K) precomputation + O(q log n) time, O(keys) memory.
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXK = 200005;
static const int LOG  = 30;     // 2^29 > 1e9, trip <= n <= 1e9
static const int LOGT = 19;     // jw % pj < K <= 2e5 < 2^18
static const int INFV = 2000000000;

static int gN, gQ, gK, gV2K;

static int v2of[MAXK];          // 2-adic valuation of a digit

// forward tables:  fup[j][d]  = digit after 2^j chain steps
//                  fsum[j][d] = sum of the added lowbit DIGITS over them
static int fup[LOG][MAXK];
static int fsum[LOG][MAXK];
// backward tables: bup[j][u] = digit 2^j steps before u
//                  bsum[j][u] = sum of the lowbit digits of those steps
//                  bct[j][u]  = number of carries among them
static int bup[LOG][MAXK];
static int bsum[LOG][MAXK];
static int bct[LOGT][MAXK];

static int clen[MAXK];          // length of the cycle containing the digit
static int ccar[MAXK];          // carries added by one full cycle
static int visited[MAXK];
static int cyc[MAXK];

// ---------------------------------------------------------------- hash ----
// open addressing, key 0 means empty (all coordinates are >= 1)
static int HCAP, HMASK;
static int *hk = 0, *hv = 0;

static void hashInit(int cap) {
    HCAP = cap;
    HMASK = cap - 1;
    hk = (int *)calloc((size_t)cap, sizeof(int));
    hv = (int *)calloc((size_t)cap, sizeof(int));
    if (!hk || !hv) { fprintf(stderr, "oom\n"); exit(1); }
}

static inline int hfind(int key) {
    unsigned idx = ((unsigned)key * 2654435761u) & (unsigned)HMASK;
    while (hk[idx] != 0 && hk[idx] != key) idx = (idx + 1) & (unsigned)HMASK;
    if (hk[idx] == 0) hk[idx] = key;
    return (int)idx;
}

// ----------------------------------------------------------- lowbit info --
// x = K^i * (q*K + d)  ->  d and w = K^i
static inline void lbinfo(int x, int &d, int &w) {
    w = 1;
    while (x % gK == 0) { x /= gK; w *= gK; }
    d = x % gK;
}

// chain head (value with q = 0) and 1-based trip of x on its chain
static int gHead, gTrip;
static void chainInfo(int x) {
    int lg = 0, y = x;
    while (y % gK == 0) { y /= gK; ++lg; }
    int top = y % gK;
    int jw = (y - top) / gK;              // q
    int pj = ccar[top], len = clen[top];
    int trip = 1 + (jw / pj) * len;
    jw %= pj;
    for (int j = LOGT - 1; j >= 0; --j) {
        if (bct[j][top] <= jw) {
            jw -= bct[j][top];
            trip += (1 << j);
            top = bup[j][top];
        }
    }
    int head = top;
    for (int i = 0; i < lg; ++i) head *= gK;
    gHead = head;
    gTrip = trip;
}

// ------------------------------------------------------------ operations --
static void doAdd(int x, int v) {
    while (x <= gN) {
        int d, w;
        lbinfo(x, d, w);
        if (v2of[d] < gV2K) {                 // bad digit: simulate one step
            int i = hfind(x);
            hv[i] ^= v;
            x += d * w;
        } else {                              // good digit: suffix on chain
            chainInfo(x);
            int t = gTrip;
            long long xx = x;
            int y = d;
            while (xx <= gN) {
                int i = hfind((int)xx);
                hv[i] ^= v;
                int j = __builtin_ctz((unsigned)t);
                xx += (long long)fsum[j][y] * w;
                y = fup[j][y];
                t += (1 << j);
            }
            return;
        }
    }
}

static int doQuery(int x) {
    int ans = 0;
    while (x > 0) {
        int d, w;
        lbinfo(x, d, w);
        if (v2of[d] < gV2K) {                 // bad digit: plain point value
            int i = hfind(x);
            ans ^= hv[i];
            x -= d * w;
        } else {                              // good digit: Fenwick prefix
            chainInfo(x);
            int t = gTrip;
            long long xx = x;
            int y = d;
            while (t > 0) {
                int i = hfind((int)xx);
                ans ^= hv[i];
                int j = __builtin_ctz((unsigned)t);
                xx -= (long long)bsum[j][y] * w;
                y = bup[j][y];
                t -= (1 << j);
            }
            x -= d * w;
        }
    }
    return ans;
}

// -------------------------------------------------------------- precompute --
static void prework(void) {
    for (int i = 1; i <= gK; ++i) v2of[i] = __builtin_ctz((unsigned)i);
    gV2K = v2of[gK];
    for (int d = 1; d < gK; ++d) {
        if (visited[d] || v2of[d] < gV2K) continue;
        int len = 0, c = d;
        do {
            cyc[len++] = c;
            visited[c] = 1;
            c = (int)(2LL * c % gK);
        } while (c != d);
        int car = 0;
        for (int i = 0; i < len; ++i)
            if (cyc[i] > gK / 2) ++car;
        for (int i = 0; i < len; ++i) {
            int u = cyc[i];
            int v = cyc[(i + len - 1) % len];
            int nx = cyc[(i + 1) % len];
            clen[u] = len;
            ccar[u] = car;
            fup[0][u] = nx;
            fsum[0][u] = u;
            bup[0][u] = v;
            bsum[0][u] = v;
            bct[0][u] = (v > gK / 2) ? 1 : 0;
        }
        for (int j = 1; j < LOG; ++j) {
            for (int i = 0; i < len; ++i) {
                int u = cyc[i];
                int nu = fup[j - 1][u];
                fup[j][u] = fup[j - 1][nu];
                long long s = (long long)fsum[j - 1][u] + fsum[j - 1][nu];
                fsum[j][u] = (s > INFV) ? INFV : (int)s;
                int pu = bup[j - 1][u];
                bup[j][u] = bup[j - 1][pu];
                long long sb = (long long)bsum[j - 1][u] + bsum[j - 1][pu];
                bsum[j][u] = (sb > INFV) ? INFV : (int)sb;
            }
        }
        for (int j = 1; j < LOGT; ++j) {
            for (int i = 0; i < len; ++i) {
                int u = cyc[i];
                bct[j][u] = bct[j - 1][u] + bct[j - 1][bup[j - 1][u]];
            }
        }
    }
}

// ------------------------------------------------------------------ main --
int main(void) {
    if (scanf("%d %d %d", &gN, &gQ, &gK) != 3) return 0;
    prework();
    hashInit(1 << 24);

    static char out[1 << 16];
    int olen = 0;
    for (int qi = 0; qi < gQ; ++qi) {
        int op, x, v;
        if (scanf("%d %d", &op, &x) != 2) break;
        if (op == 1) {
            scanf("%d", &v);
            if (v) doAdd(x, v);       // xor 0 is a no-op, skip the walk
        } else {
            int ans = doQuery(x);
            char tmp[12];
            int len = 0;
            if (ans == 0) tmp[len++] = '0';
            while (ans > 0) { tmp[len++] = (char)('0' + ans % 10); ans /= 10; }
            if (olen > (1 << 16) - 16) { fwrite(out, 1, olen, stdout); olen = 0; }
            while (len) out[olen++] = tmp[--len];
            out[olen++] = '\n';
        }
    }
    if (olen) fwrite(out, 1, olen, stdout);
    return 0;
}
