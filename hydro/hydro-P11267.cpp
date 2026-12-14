/* Hydro P11267 / Luogu P11267  [MX-S5-T1] Kingdom's Edge   (ASCII only)
 * C++14, standard IO only.
 *
 * ---------------------------------------------------------------- MODEL
 * T = S repeated forever, |S| = n, positions are 1-based.
 * From position i:
 *   - if the window (i, i+m] contains a '1', move to the FARTHEST such '1';
 *   - otherwise move to i+1.
 * Hence f(i) = L(i+m) if L(i+m) > i, else i+1, where L(x) is the largest
 * position <= x carrying a '1'.  With x = Q*n + R (1 <= R <= n):
 *   L(x) = Q*n + prv[R]        if the prefix S[1..R] holds a '1',
 *        = Q*n + last1 - n     otherwise (the '1' comes from period Q-1).
 * prv[] and last1 are prefix data of one period, so L(x) is O(1).
 *
 * -------------------------------------------------------- PERIODICITY
 * The rule is invariant under a shift of n, so f(i+n) = f(i) + n.  For the
 * residue r = ((x-1) mod n)+1 this gives the exact affine form
 *        f(x) = x + d(r),        d(r) = f(r) - r  > 0,
 * so the residue alone decides the next residue, and one move adds d(r).
 * Therefore the position after t moves started at s is
 *        s + d(r_0) + d(r_1) + ... + d(r_{t-1}).
 *
 * ------------------------------------------------------------- LIFTING
 * r -> residue(f(r)) is a functional graph on n nodes.  Binary lifting:
 *   up[j][r] = residue reached after 2^j moves from r,
 *   ds[j][r] = total displacement of those 2^j moves, taken mod p.
 * k <= 1e18 < 2^60, so 60 levels answer any query in 60 steps.
 * Each query is answered as s + (sum of ds[j][r] over the set bits of k).
 *
 * ------------------------------------------------------------- COMPLEXITY
 * Preprocessing O(n log k), queries O(q log k), memory O(n log k).
 * n = q = 2e5, log k = 60  ->  ~1.2e7 table cells (8 bytes each) = 96 MB,
 * measured 0.16 s CPU / 95 MiB (Apple M-series, -O2) on a full-size test.
 *
 * Special case: S contains no '1' at all -> the else-branch always fires,
 * every move is i -> i+1, answer is s+k.
 */
#include <cstdio>
#include <cstdlib>
#include <vector>

static const int MOD = 1000000007;
static const int LOG = 60;   /* k <= 1e18 < 2^60 */

/* One lifting cell: next residue and the displacement it costs, both mod p
 * (displacement reduced mod p; only the final answer is needed mod p). */
struct Ent {
  int nx;   /* residue after 2^j moves, in [1, n] */
  int ds;   /* displacement of those moves, mod MOD  */
};

/* ---------------- fast input (fread based, no iostream) ---------------- */
static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;

static inline int gc() {
  if (ipos == ilen) {
    ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
    ipos = 0;
    if (ilen == 0) return -1;
  }
  return (unsigned char)ibuf[ipos++];
}

static inline long long readInt() {
  int c = gc();
  while (c != -1 && (c < '0' || c > '9')) c = gc();
  long long v = 0;
  while (c >= '0' && c <= '9') {
    v = v * 10 + (c - '0');
    c = gc();
  }
  return v;
}

int main() {
  int n = (int)readInt();
  long long m = readInt();
  int q = (int)readInt();

  static char S[200005];
  {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    for (int i = 1; i <= n && c != -1; i++) {
      S[i] = (char)c;
      c = gc();
    }
  }

  /* prv[i] = largest index <= i inside one period that holds a '1' (0: none) */
  static int prv[200005];
  int last1 = 0;
  for (int i = 1; i <= n; i++) {
    if (S[i] == '1') last1 = i;
    prv[i] = last1;
  }

  /* No '1' anywhere: i -> i+1 every move. */
  if (last1 == 0) {
    for (int i = 0; i < q; i++) {
      long long s = readInt();
      long long k = readInt();
      printf("%lld\n", (s % MOD + k % MOD) % MOD);
    }
    return 0;
  }

  /* Queries are read first so that all 60 lifting levels can be applied
   * layer by layer: one 1.6 MB row stays hot in cache per level, which is
   * markedly faster than walking 60 scattered rows per query. */
  std::vector<int> qr(q);            /* current residue      */
  std::vector<int> qa(q);            /* accumulated add, mod p */
  std::vector<long long> qk(q);      /* remaining step bits  */
  std::vector<int> qs(q);            /* s mod p, for output  */
  for (int i = 0; i < q; i++) {
    long long s = readInt();
    long long k = readInt();
    qr[i] = (int)((s - 1) % n) + 1;
    qs[i] = (int)(s % MOD);
    qk[i] = k;
    qa[i] = 0;
  }

  std::vector<Ent> tbl((size_t)LOG * (n + 1));

  /* level 0: one move */
  for (int r = 1; r <= n; r++) {
    long long x = (long long)r + m;          /* right end of the window */
    long long Q = (x - 1) / n;               /* 0-based period index of x */
    int R = (int)((x - 1) % n) + 1;          /* 1-based offset of x */
    long long L;                             /* last '1' at or before x */
    if (prv[R] > 0) L = Q * (long long)n + prv[R];
    else            L = Q * (long long)n + last1 - n;
    long long f = (L > (long long)r) ? L : (long long)r + 1;
    tbl[r].nx = (int)((f - 1) % n) + 1;
    tbl[r].ds = (int)((f - r) % MOD);
  }

  /* level j from level j-1 */
  for (int j = 1; j < LOG; j++) {
    Ent* cu = &tbl[(size_t)j * (n + 1)];
    const Ent* pu = &tbl[(size_t)(j - 1) * (n + 1)];
    for (int r = 1; r <= n; r++) {
      int mid = pu[r].nx;
      cu[r].nx = pu[mid].nx;
      int v = pu[r].ds + pu[mid].ds;
      if (v >= MOD) v -= MOD;
      cu[r].ds = v;
    }
  }

  /* apply every level to every query whose k has that bit set */
  for (int j = 0; j < LOG; j++) {
    const Ent* cu = &tbl[(size_t)j * (n + 1)];
    const long long bit = 1LL << j;
    for (int i = 0; i < q; i++) {
      if (qk[i] & bit) {
        const Ent& e = cu[qr[i]];
        int v = qa[i] + e.ds;
        if (v >= MOD) v -= MOD;
        qa[i] = v;
        qr[i] = e.nx;
      }
    }
  }

  for (int i = 0; i < q; i++) {
    int v = qs[i] + qa[i];
    if (v >= MOD) v -= MOD;
    printf("%d\n", v);
  }
  return 0;
}
