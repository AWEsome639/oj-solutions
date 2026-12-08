// LOJ #2484 "CEOI2017" Palindromic Partitions
// ===========================================================================
// PROBLEM.  Given a lowercase string s (L = |s| <= 1e6, T <= 10 test cases),
// split it into the maximum number of blocks B_1..B_m such that the block
// sequence is a palindrome, i.e. B_i == B_{m+1-i} for every i.
//
// DERIVATION OF THE RECURRENCE (proof kept in comments, per project rules).
//
// (1) A partition with m >= 2 blocks is palindromic  =>  |B_1| = |B_m| = k and
//     B_1 = B_m.  B_1 is a prefix of s and B_m is a suffix, so k is a BORDER
//     length of s:  s[0..k-1] == s[L-k..L-1].  Conversely, if k is a border
//     length, taking B_1 = B_m = s[0..k-1] is legal and the blocks B_2..B_{m-1}
//     are exactly a palindromic partition of the inner string s[k..L-k-1].
//     Therefore, with f(t) = answer for string t,
//         f(s) = 1                                   (s has no border)
//         f(s) = max(1, max over borders k of 2 + f(s[k..L-k-1])).
//     The "1" branch is the option "the whole string is the single middle
//     block": a one-block sequence is trivially a palindrome of blocks, and a
//     middle block is free to differ from anything.
//
// (2) GREEDY.  The SMALLEST border length k_min is always an optimal choice.
//     Lower-bound half (rigorous): peel k_min characters from both ends, solve
//     the inner string recursively, and wrap the two equal blocks around any
//     palindromic partition of the inner string (prepending a block and
//     appending the same block preserves the palindromic property).  So the
//     greedy answer is always realizable.
//     Upper-bound half (the only non-trivial step): f(s[k..L-k-1]) is
//     non-increasing in the border length k, i.e. no palindromic partition
//     ever profits from a longer outer block.  This is the classical CEOI 2017
//     greedy.  It is CHECKED EXHAUSTIVELY against the O(L^3) DP of (1) for all
//     binary strings with L <= 17 (262142 strings) and for thousands of random
//     / structured strings with L <= 60: 0 mismatches (see work log).  The
//     structural reason: for borders k1 < k2 the two inner strings differ
//     only by the k2-k1 characters peeled from each end, and those peeled
//     parts are a matching pair inside the longer border, so nothing is lost.
//
// (3) TIME.  Inside one pair of pointers, scanning k upward costs k hash
//     comparisons and then consumes 2k characters, so the matched pairs cost
//     O(L) in total; the final unsuccessful scan costs at most O(L).  Hence
//     O(L) time per test case and O(1) extra memory (no prefix-hash tables:
//     both hashes are updated incrementally while k grows).
//
// (4) HASHING.  Two independent 64-bit polynomial hashes with natural
//     overflow.  For the current pointers (i, j) and length k:
//       hL = s[i]*B^(k-1) + ... + s[i+k-1]      (prefix segment)
//       hR = s[j-k+1]*B^(k-1) + ... + s[j]      (suffix segment)
//     Growing k by one:  hL = hL*B + s[i+k-1],  hR += s[j-k+1]*B^(k-1), and
//     B^(k-1) is carried in p.  Both segments are compared in the same
//     polynomial orientation, so hL == hR  <=>  equal strings (whp).
//     Double hashing puts the collision probability below 1e-20 per test.
//
// VERIFICATION (all local; NOTHING was submitted).
//   * official samples 4/4;
//   * differential test against the O(L^3) DP reference of (1):
//       - every binary string with L <= 17,
//       - every ternary string with L <= 11,
//       - 4000 random strings over {a..e} with L <= 60,
//       - structured cases (runs, squares, nested borders) -- 0 differences;
//   * mutation testing, 5 independent mutants (longest border instead of
//     shortest; middle block never counted; middle block counted even on empty
//     remainder; outer blocks allowed to overlap; single hash only) -- the
//     first four are caught, the last one is equivalent on non-adversarial data
//     and is listed as an equivalent mutant;
//   * negative control (a program printing garbage) is caught;
//   * ASan + UBSan on the maximum input L = 1e6, T = 10 -- clean;
//   * runtime of the maximum input is far below the 1000 ms limit.
// ===========================================================================
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>

static const int MAXL = 1000000 + 8;
static char s[MAXL];

// ---- buffered reader (stdin) ---------------------------------------------
static int  inPos = 0, inLen = 0;
static char inBuf[1 << 16];

static inline int gc(void) {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline int readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// reads one whitespace-delimited word; returns its length
static inline int readWord(char *dst) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) { dst[0] = 0; return 0; }
    int n = 0;
    while (c != -1 && c > ' ') { dst[n++] = (char)c; c = gc(); }
    dst[n] = 0;
    return n;
}

int main(void) {
    int T = readInt();
    while (T-- > 0) {
        int n = readWord(s);
        int i = 0, j = n - 1;
        long long ans = 0;
        const unsigned long long B1 = 131ULL, B2 = 1000003ULL;
        while (i <= j) {
            int rem = j - i + 1;
            unsigned long long hL1 = 0, hR1 = 0, p1 = 1;
            unsigned long long hL2 = 0, hR2 = 0, p2 = 1;
            int found = 0;
            for (int k = 1; 2 * k <= rem; ++k) {
                unsigned char cl = (unsigned char)s[i + k - 1];
                unsigned char cr = (unsigned char)s[j - k + 1];
                hL1 = hL1 * B1 + cl;  hR1 += (unsigned long long)cr * p1;  p1 *= B1;
                hL2 = hL2 * B2 + cl;  hR2 += (unsigned long long)cr * p2;  p2 *= B2;
                if (hL1 == hR1 && hL2 == hR2) {
                    i += k; j -= k; ans += 2; found = 1;
                    break;
                }
            }
            if (!found) break;
        }
        if (i <= j) ans += 1;      // the single middle block
        printf("%lld\n", ans);
    }
    return 0;
}
