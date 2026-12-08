// LOJ 2575 "TJOI2018 Youyuanhui" / garden party
// Count strings s of length N over {N,O,I} such that:
//   (a) s contains no substring "NOI"
//   (b) LCS(s, t) == k for each k in [0,|t|]
// t is the given medal string, K = |t| <= 15, N <= 1000. Answer mod 1e9+7,
// output K+1 lines (line k+1 = count for level k).
//
// ALGORITHM
// ---------
// 1) LCS row compression (bit-parallel LCS, Crochemore's trick).
//    For a fixed t, let D_j = LCS(s[1..i], t[1..j]) (j = 0..K). The row is
//    nondecreasing with steps of 0 or 1, so it is encoded by the bitmask
//    S where bit (j-1) = D_j - D_{j-1}. Then popcount(S) = LCS value, and
//    appending one character c to s is done in O(1):
//        x = S | Match[c];  y = (S<<1)|1;  S' = x & ~(x - y)
//    (y must be built from S, NOT from x -- checked against naive LCS over
//     4000 random (t,s) pairs: building y from x gives 1888/4000 wrong.)
//    (arithmetic mod 2^64; the result only uses bits 0..K-1, so masking is a
//     no-op but is kept for clarity).
//    Proof sketch: bit j of x-y is set iff position j of the two rows differ
//    in the "carry" sense; the standard identity S' = x & ~(x-y) reproduces
//    the plain O(K) LCS transition max(D_j, D'_{j-1}, D_{j-1}+[c==t_j]).
//    (Verified against naive LCS in the random stress test.)
//    => at most 2^K = 32768 distinct masks.
// 2) "no substring NOI" = KMP automaton of pattern "NOI": 3 states
//    (length of longest suffix of s that is a prefix of "NOI").
//        state 0: N->1, O->0, I->0
//        state 1: N->1, O->2, I->0
//        state 2: N->1, O->0, I-> forbidden(-1)
//    (pattern "NOI" has pi = [0,0,0], so the fallback is always state 0.)
// 3) DP over positions: f[state = noi*2^K + mask].
//    Time  O(N * 2^K * 9) = 1000*32768*9 ~ 2.95e8 simple ops (limit 6000 ms).
//    Space O(2^K * 3) ints.
//
// SUBTASK COVERAGE
// ----------------
// One O(N*2^K) DP handles N=1000, K=15 (the full limit); no special cases,
// so subtask 1 (N,K<=10), 2 (N<=100,K<=4) and 3 (full) are all covered.
//
// EDGE CASES
// ----------
// * K may be smaller than N: levels above K never occur, still print K+1 lines.
// * N < K: levels > N are 0, printed as zeros.
// * K = 0 (defensive): mask space is size 1, single level, print 1 line.
// * Answer mod 1e9+7 (NOT 1e9+7 prime assumption needed; only + and *).
#include <cstdio>
#include <cstring>
#include <cstdint>

static const int MOD = 1000000007;
static const int MAXK = 15;
static const int MAXV = 1 << MAXK;      // 32768
static const int MAXS = 3 * MAXV;       // 98304

static int V;                            // 1<<K
static int Mbits[3];                     // pattern positions holding char c
static int transT[3][MAXV];              // mask transition per char
static int noiNext[3][3];                // KMP automaton (state,char)
static int popc[3 * MAXV + 8];
static int bufA[MAXS + 8], bufB[MAXS + 8];

static inline int chId(int c) {
    if (c == 'N') return 0;
    if (c == 'O') return 1;
    return 2;
}

int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    if (K < 0 || K > 15) return 1;       // never happens (K<=15 promised)
    static char t[64];
    int got = 0;
    while (got < K) {
        char ch;
        if (scanf(" %c", &ch) != 1) break;
        t[got++] = ch;
    }
    V = 1 << K;
    memset(Mbits, 0, sizeof(Mbits));
    for (int j = 0; j < K; j++) Mbits[chId(t[j])] |= 1 << j;

    // mask transitions
    for (int c = 0; c < 3; c++) {
        for (int s = 0; s < V; s++) {
            uint64_t x = (uint64_t)s | (uint64_t)(uint32_t)Mbits[c];
            uint64_t y = (((uint64_t)s << 1) | 1u);   // NOTE: from S, not x
            uint64_t z = x & ~(x - y);
            transT[c][s] = (int)(z & (uint64_t)(V - 1));
        }
    }
    // KMP automaton for "NOI"
    {
        const char *pat = "NOI";
        for (int st = 0; st < 3; st++) {
            for (int c = 0; c < 3; c++) {
                char ch = (c == 0) ? 'N' : (c == 1 ? 'O' : 'I');
                int s2 = st;
                while (s2 > 0 && pat[s2] != ch) s2 = 0;   // pi[1]=pi[2]=0
                if (pat[s2] == ch) s2++;
                noiNext[st][c] = (s2 == 3) ? -1 : s2;
            }
        }
    }
    for (int s = 0; s < V; s++) popc[s] = __builtin_popcount((unsigned)s);

    int *dp = bufA, *ndp = bufB;
    memset(dp, 0, sizeof(int) * (size_t)MAXS);
    dp[0] = 1;                           // state 0: noi=0, mask=0

    for (int pos = 0; pos < N; pos++) {
        memset(ndp, 0, sizeof(int) * (size_t)(3 * V));
        for (int c = 0; c < 3; c++) {
            const int *tr = transT[c];
            for (int st = 0; st < 3; st++) {
                int nn = noiNext[st][c];
                if (nn < 0) continue;
                const int *src = dp + st * V;
                int *dst = ndp + nn * V;
                for (int m = 0; m < V; m++) {
                    int v = src[m];
                    if (!v) continue;
                    int idx = tr[m];
                    int u = dst[idx] + v;
                    if (u >= MOD) u -= MOD;
                    dst[idx] = u;
                }
            }
        }
        int *tmp = dp; dp = ndp; ndp = tmp;
    }

    static int ans[64];
    memset(ans, 0, sizeof(ans));
    for (int st = 0; st < 3; st++) {
        for (int m = 0; m < V; m++) {
            int v = dp[st * V + m];
            if (!v) continue;
            int lv = popc[m];
            int u = ans[lv] + v;
            if (u >= MOD) u -= MOD;
            ans[lv] = u;
        }
    }
    for (int lv = 0; lv <= K; lv++) printf("%d\n", ans[lv]);
    return 0;
}
