// ============================================================================
// bzoj P2958   [National Training Team 2012]   Sequence Colouring
// Hydro: https://hk3.hydro.ac/p/bzoj-P2958
//
// Given n, k and a string S over {B, W, X}, colour every X with B or W.
// Count (mod 1e9+7) the colourings for which there exist integers a,b,c,d with
//     1 <= a <= b < c <= d <= n,
//     b = a + k - 1,  d = c + k - 1,
//     S[a..b] = "BB..B" (k copies),  S[c..d] = "WW..W" (k copies).
//
// ---------------------------------------------------------------------------
// DERIVATION
// ---------------------------------------------------------------------------
// Call a k-window of a colouring "B-ok" if it is k consecutive B, "W-ok" if it
// is k consecutive W.  Put
//     Bends   = { b : the k-window ending at b is B-ok }
//     Wstarts = { c : the k-window starting at c is W-ok }
//
// LEMMA 1.  A valid (a,b,c,d) exists  <=>  min(Bends) < max(Wstarts).
//   (=>) that pair has b < c, so min(Bends) <= b < c <= max(Wstarts).
//   (<=) take b = min(Bends) and c = max(Wstarts); then b < c, so the two
//        windows themselves are a valid (a,b,c,d) with a = b-k+1, d = c+k-1.
//        (a >= 1 and d <= n hold because the windows live inside [1,n].)
//
// Therefore with T = 2^(number of X)
//     answer = T - #{ colourings with min(Bends) >= max(Wstarts) }        (bad)
// and the bad colourings split into two disjoint families:
//     (1) Bends empty                      -> the whole string has no B-ok window
//     (2) Bends non-empty; the FIRST B-ok window ends at some P in [k,n] and
//         the suffix P+1..n contains no W-ok window.
// Disjoint because (1) has no first window; exhaustive because for a bad
// colouring with a first window ending at P, max(Wstarts) <= P, and every W-ok
// window that met [P+1,n] would start at > P; W-ok windows that start at <= P
// either lie inside [1,P] (allowed) or contain position P, which is B, so they
// cannot exist.  Hence "max(Wstarts) <= P" <=> "suffix P+1..n has no W-ok
// window", which makes family (2) a product of independent prefix/suffix counts.
//
// ---------------------------------------------------------------------------
// COUNTING "NO B-OK WINDOW" IN O(n)
// ---------------------------------------------------------------------------
// out[i] = # colourings of t[1..i] with no B-ok window.  Classify by position
// t of the last W (t = 0 means "no W at all"); then t+1..i are all B, so
//     out[i] = sum_{t=lo..i} outp[t],    outp[t] = wc[t] * out[t-1],
// where wc[t] = 1 unless t must be B, and outp[0] = 1 (whole prefix all B).
//     lo = max(rs[i]-1, i-k+1, 0)
//   * t >= rs[i]-1 keeps t+1..i inside the maximal all-B-compatible suffix
//     (rs[i] = first index of that suffix; a real W resets it to i+1),
//   * t >= i-k+1 keeps the trailing B run at length <= k-1,
//   * t >= 0.
// With prefix sums of outp every i costs O(1), so out[] is O(n).
//
// ---------------------------------------------------------------------------
// THE SUM FOR FAMILY (2)
// ---------------------------------------------------------------------------
// "First B-ok window ends exactly at P" means
//   * S[P-k+1..P] can all be B            <=>  rs[P] <= P-k+1,
//   * S[P-k] is forced to be W (P > k)    <=>  count is Ap[P-k] = wc[P-k]*A[P-k-1]
//     (P == k: empty prefix, count 1),
//   * the prefix 1..P-k already has no B-ok window (A[P-k] / Ap[P-k]).
// Why is S[P-k] = W necessary?  If it were B then P-k..P-1 would be a B-ok
// window ending before P.  Why is it sufficient together with the other two?
// Windows ending at q < P either lie in 1..P-k (excluded by the prefix count)
// or start at <= P-k, and the only such window that could be all B is blocked
// by the real W at position P-k.                                   QED
// The suffix factor is the same "no W-ok window" count computed on the string
// reversed with B <-> W swapped: AR[m] = # colourings of S[n-m+1..n] with no
// W-ok window, so the factor for suffix P+1..n is AR[n-P].
//
// Complexity: O(n) time, O(n) memory, all loops iterative.
// Overflow: every stored value is < MOD <= 1e9+7, the only product is
// (Ap[P-k] * AR[n-P]) < (1e9+6)^2 = 1.000000012e18 < 9.223e18 = LLONG_MAX
// (9.22x head room), so 64-bit accumulators suffice; there is no signed
// subtraction below -1e9 anywhere.
// ============================================================================

#include <cstdio>

static const int MOD = 1000000007;
static const int MAXN = 1000005;

static char S[MAXN + 2];
static char T[MAXN + 2];   // reversed copy with B <-> W swapped
static int  A[MAXN + 2];   // A[i]  : colourings of 1..i with no B-ok window
static int  Ap[MAXN + 2];  // Ap[i] : same and position i is W        (Ap[0] = 1)
static int  Sp[MAXN + 2];  // Sp[i] : sum_{t<=i} Ap[t]
static int  Rs[MAXN + 2];  // Rs[i] : first index of the all-B-compatible suffix ending at i
static int  Ar[MAXN + 2];  // reversed pass: same role as A
static int  Qp[MAXN + 2];
static int  Qs[MAXN + 2];
static int  Qr[MAXN + 2];

// out[i] = # colourings of t[1..i] containing no k consecutive B.
// Recurrence and the three lower-bound arguments are in the header comment.
static void noWindow(const char* t, int n, int k,
                     int* out, int* outp, int* outsp, int* rs) {
    outp[0] = 1;
    outsp[0] = 1;
    out[0] = 1;
    rs[0] = 1;
    int r = 1;
    for (int i = 1; i <= n; ++i) {
        if (t[i] == 'W') r = i + 1;              // a real W ends the B-compatible suffix
        rs[i] = r;
        outp[i] = (t[i] == 'B') ? 0 : out[i - 1]; // appending a W never makes a B window
        int acc = outsp[i - 1] + outp[i];         // < 2*(MOD-1) < INT_MAX
        if (acc >= MOD) acc -= MOD;
        outsp[i] = acc;
        int lo = r - 1;
        if (lo < i - k + 1) lo = i - k + 1;
        if (lo < 0) lo = 0;
        long long v = outsp[i] - (lo > 0 ? outsp[lo - 1] : 0);
        v %= MOD;
        if (v < 0) v += MOD;
        out[i] = (int)v;
    }
}

int main() {
    int n, k;
    // The statement has a single test case; the loop also accepts several
    // concatenated cases and then prints exactly one line per case.
    while (scanf("%d %d", &n, &k) == 2) {
        if (scanf("%s", S + 1) != 1) break;
        if (k <= 0 || k > n) {                   // no k-window can exist at all
            printf("0\n");
            continue;
        }
        int nx = 0;                              // number of free positions
        for (int i = 1; i <= n; ++i) if (S[i] == 'X') ++nx;

        noWindow(S, n, k, A, Ap, Sp, Rs);

        for (int i = 1; i <= n; ++i) {
            char c = S[n - i + 1];
            T[i] = (c == 'B') ? 'W' : (c == 'W' ? 'B' : 'X');
        }
        noWindow(T, n, k, Ar, Qp, Qs, Qr);

        long long total = 1;                     // 2^(#X) mod MOD
        for (int i = 0; i < nx; ++i) total = total * 2 % MOD;

        long long bad = A[n];                    // family (1)
        for (int P = k; P <= n; ++P) {           // family (2)
            if (Rs[P] <= P - k + 1) {
                bad += (long long)Ap[P - k] * Ar[n - P] % MOD;
                if (bad >= MOD) bad -= MOD;
            }
        }
        long long ans = (total - bad) % MOD;
        if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
