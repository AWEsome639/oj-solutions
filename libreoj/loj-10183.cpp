// LOJ 10183 "Yi Ben Tong 5.5 Exercise 4" Stock Trading  (original: SCOI2010 Stock Trading)
// ---------------------------------------------------------------------------
// Statement
//   There are T days. On day i the buying price is AP_i, the selling price is
//   BP_i; at most AS_i shares may be bought and at most BS_i shares may be sold
//   in one transaction; holdings must always be <= MaxP; between two
//   transactions (a buy or a sell is one transaction) at least W days must
//   pass: after trading on day i, days i+1..i+W are frozen. Start with cash 0
//   (unlimited capital, so buying just makes cash negative) and 0 shares.
//   Maximize the cash after day T.
//
// States and transitions (derivation)
//   f[i][j] := maximum cash after the first i days with exactly j shares held.
//   End of day i can only come from:
//     (a) no transaction on day i  -> f[i][j] >= f[i-1][j]
//     (b) day i is the FIRST transaction: buy j shares -> f[i][j] >= -j*AP_i
//         (0 <= j <= AS_i)
//     (c) buy (j-k) shares on day i, the previous transaction happened on a day
//         <= i-W-1:
//           f[i][j] >= f[i-W-1][k] + k*AP_i - j*AP_i,  k in [j-AS_i, j-1]
//     (d) sell (k-j) shares on day i, previous transaction <= i-W-1:
//           f[i][j] >= f[i-W-1][k] + k*BP_i - j*BP_i,  k in [j+1, j+BS_i]
//   Why previous transaction <= i-W-1: if a transaction happened on day t with
//   t > i-W-1 then day i is frozen; hence the last transaction before day i is
//   at most i-W-1. Taking the whole row f[i-W-1] as the source covers every
//   legal predecessor (that row itself already carries "trade even earlier").
//   The first transaction has no predecessor, handled by (b), which is not
//   restricted by W.
//
// Monotone-queue optimization
//   In (c), AP_i is a constant for fixed i:
//     f[i][j] = max_{k in [j-AS_i, j-1]} ( f[i-W-1][k] + k*AP_i ) - j*AP_i
//   j grows, the window [j-AS_i, j-1] moves right on both ends, so a deque
//   holding indices with decreasing values of f[i-W-1][k] + k*AP_i gives the
//   max in O(1) amortized per j.
//   (d) is symmetric: scan j downwards, window [j+1, j+BS_i], keep
//     max( f[i-W-1][k] + k*BP_i ), then subtract j*BP_i.
//
// Answer
//   max(0, max_{0<=j<=MaxP} f[T][j]); doing nothing yields 0.
//
// Complexity O(T*MaxP) time, O(T*MaxP) memory; T,MaxP <= 2000.
// Numbers: one day moves at most 2000*1000 = 2e6, over 2000 days the total is
//   below about 4e9, so all DP values are 64-bit. NEG = -4e18; adding
//   k*P (<= 2e6) to it cannot overflow int64.
// ---------------------------------------------------------------------------
// Pure ASCII source; standard IO (judgeInfo has no fileIo field, no freopen).
#include <cstdio>
#include <algorithm>

static const int MAXT = 2005;
static const int MAXP = 2005;

static long long f[MAXT][MAXP];   // f[i][j]
static int ap[MAXT], bp[MAXT], as[MAXT], bs[MAXT];
static int dq[MAXP];              // monotone deque of indices

int main() {
    int T, MaxP, W;
    if (scanf("%d %d %d", &T, &MaxP, &W) != 3) return 0;
    for (int i = 1; i <= T; ++i) {
        if (scanf("%d %d %d %d", &ap[i], &bp[i], &as[i], &bs[i]) != 4) return 0;
    }

    const long long NEG = -4000000000000000000LL;  // -4e18

    for (int j = 0; j <= MaxP; ++j) f[0][j] = (j == 0 ? 0LL : NEG);

    for (int i = 1; i <= T; ++i) {
        // (a) no transaction on day i
        for (int j = 0; j <= MaxP; ++j) f[i][j] = f[i - 1][j];
        // (b) first transaction is a buy on day i
        int lim = std::min(as[i], MaxP);
        for (int j = 0; j <= lim; ++j) {
            long long cand = -(long long)j * ap[i];
            if (cand > f[i][j]) f[i][j] = cand;
        }
        int prev = i - W - 1;
        if (prev >= 1) {
            // (c) buy: j ascending, window k in [j-AS_i, j-1]
            int head = 0, tail = 0;
            for (int j = 0; j <= MaxP; ++j) {
                while (head < tail && dq[head] < j - as[i]) ++head;
                int k = j - 1;
                if (k >= 0 && f[prev][k] > NEG / 2) {
                    long long vk = f[prev][k] + (long long)k * ap[i];
                    while (head < tail) {
                        int b = dq[tail - 1];
                        long long vb = f[prev][b] + (long long)b * ap[i];
                        if (vb <= vk) --tail; else break;
                    }
                    dq[tail++] = k;
                }
                if (head < tail) {
                    int b = dq[head];
                    long long cand = f[prev][b] + (long long)b * ap[i]
                                     - (long long)j * ap[i];
                    if (cand > f[i][j]) f[i][j] = cand;
                }
            }
            // (d) sell: j descending, window k in [j+1, j+BS_i]
            head = tail = 0;
            for (int j = MaxP; j >= 0; --j) {
                while (head < tail && dq[head] > j + bs[i]) ++head;
                int k = j + 1;
                if (k <= MaxP && f[prev][k] > NEG / 2) {
                    long long vk = f[prev][k] + (long long)k * bp[i];
                    while (head < tail) {
                        int b = dq[tail - 1];
                        long long vb = f[prev][b] + (long long)b * bp[i];
                        if (vb <= vk) --tail; else break;
                    }
                    dq[tail++] = k;
                }
                if (head < tail) {
                    int b = dq[head];
                    long long cand = f[prev][b] + (long long)b * bp[i]
                                     - (long long)j * bp[i];
                    if (cand > f[i][j]) f[i][j] = cand;
                }
            }
        }
    }

    long long ans = 0;
    for (int j = 0; j <= MaxP; ++j) ans = std::max(ans, f[T][j]);
    printf("%lld\n", ans);
    return 0;
}
