// LibreOJ #2889 「POI 1997」基因串 (Genotype)
//
// Model: a context-free grammar in Chomsky normal form.  Each of the n rules
// "a1 a2 a3" means  a1 -> a2 a3  (uppercase letters; terminals and
// nonterminals share the same 26-letter alphabet).
//
// A genotype T is producible iff there is an L >= 1 with
//     S^L  ==>*  T            (S = the "special gene", letter 'S')
// and we want the smallest such L.
//
// Two independent DPs, both exact:
//   1) dp[l][r] = 26-bit mask of letters X with  X ==>* T[l..r)   (CYK).
//      Base:  X ==>* T[i] in zero steps, so dp[i][i+1] = { T[i] }.
//      Step:  dp[l][r] = OR_{l<m<r} { X : X -> a b, a in dp[l][m], b in dp[m][r] }.
//   2) best[r] = min number of S's that derive T[0..r):
//      best[0] = 0,  best[r] = min{ best[l]+1 : 'S' in dp[l][r] }.
//      (Shortest path over the DAG of split points.)
//
// No modular arithmetic is involved: the answer is a plain count <= 100, so
// there is no modulus, no primality question and no modular inverse.
//
// Per query of length L: O(L^3) triple visits, each costing
// min(popcount(mask1), popcount(mask2)) two-table lookups, plus O(L^2) for
// the second DP.

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>

namespace {

const int ALPHA = 26;
const int HALF = 13;                 // split point of the 26-bit mask
const int HSIZE = 1 << HALF;         // 8192
const int MAXL = 105;                // max genotype length (problem: 100)

// pairMask[a][b] = mask of letters X such that the rule (X -> a b) exists.
uint32_t pairMask[ALPHA][ALPHA];

// Rule X -> a b, so the two symbols are ordered: a lookup table for "fix a,
// ask about the mask of b" and a transposed one for "fix b, ask about a".
// Both are split into a low and a high 13-bit half so each query is 2 loads.
//
//   rowLo[a][x] = OR_{b in x}             pairMask[a][b]
//   rowHi[a][x] = OR_{b in (x << HALF)}   pairMask[a][b]
//   colLo[b][x] = OR_{a in x}             pairMask[a][b]
//   colHi[b][x] = OR_{a in (x << HALF)}   pairMask[a][b]
uint32_t rowLo[ALPHA][HSIZE];
uint32_t rowHi[ALPHA][HSIZE];
uint32_t colLo[ALPHA][HSIZE];
uint32_t colHi[ALPHA][HSIZE];

inline int ctz32(uint32_t x) { return __builtin_ctz(x); }
inline int pop32(uint32_t x) { return __builtin_popcount(x); }

const uint32_t FULL = (1u << ALPHA) - 1;

// Combined result of  dp[l][m] x dp[m][r].  The same pair of masks shows up
// over and over (a shortening grammar has few distinct masks), so a small
// direct-mapped memo pays for itself.  Keys are initialised to an impossible
// mask, so a hit is always genuine.
struct CacheEnt { uint32_t k1, k2, res; };
const int CACHE_BITS = 13;
const int CACHE_SIZE = 1 << CACHE_BITS;
CacheEnt cache[CACHE_SIZE];

uint32_t combineSlow(uint32_t m1, uint32_t m2) {
    uint32_t res = 0;
    if (pop32(m1) <= pop32(m2)) {
        while (m1) {
            int a = ctz32(m1);
            m1 &= m1 - 1;
            res |= rowLo[a][m2 & (HSIZE - 1)] | rowHi[a][m2 >> HALF];
        }
    } else {
        while (m2) {
            int b = ctz32(m2);
            m2 &= m2 - 1;
            res |= colLo[b][m1 & (HSIZE - 1)] | colHi[b][m1 >> HALF];
        }
    }
    return res;
}

inline uint32_t combine(uint32_t m1, uint32_t m2) {
    uint32_t h = ((m1 * 0x9E3779B1u) ^ (m2 * 0x85EBCA77u)) >> (32 - CACHE_BITS);
    CacheEnt &e = cache[h];
    if (e.k1 == m1 && e.k2 == m2) return e.res;
    uint32_t r = combineSlow(m1, m2);
    e.k1 = m1; e.k2 = m2; e.res = r;
    return r;
}

} // namespace

int main() {
    int n = 0;
    if (std::scanf("%d", &n) != 1) return 0;
    if (n < 0) return 0;

    for (int i = 0; i < n; ++i) {
        char r[8];
        std::memset(r, 0, sizeof(r));
        if (std::scanf("%7s", r) != 1) return 0;
        int a = r[0] - 'A';
        int b = r[1] - 'A';
        int c = r[2] - 'A';
        if (a < 0 || a >= ALPHA || b < 0 || b >= ALPHA || c < 0 || c >= ALPHA) continue;
        pairMask[b][c] |= (1u << a);
    }

    // ---- lookup tables (built once, valid for every query) ------------------
    for (int a = 0; a < ALPHA; ++a) {
        rowLo[a][0] = 0;
        rowHi[a][0] = 0;
        colLo[a][0] = 0;
        colHi[a][0] = 0;
    }
    for (int a = 0; a < ALPHA; ++a) {
        for (int x = 1; x < HSIZE; ++x) {
            int low = x & (-x);
            int i = ctz32((uint32_t)low);
            rowLo[a][x] = rowLo[a][x ^ low] | pairMask[a][i];
            rowHi[a][x] = rowHi[a][x ^ low] | pairMask[a][i + HALF];
            colLo[a][x] = colLo[a][x ^ low] | pairMask[i][a];
            colHi[a][x] = colHi[a][x ^ low] | pairMask[i + HALF][a];
        }
    }

    std::memset(cache, 0xFF, sizeof(cache));

    int k = 0;
    if (std::scanf("%d", &k) != 1) return 0;
    if (k < 0) return 0;

    const uint32_t SBIT = 1u << ('S' - 'A');
    const int INF = 1000000;

    std::vector<uint32_t> dp((size_t)(MAXL + 1) * (MAXL + 1), 0u);
    std::vector<int> best((size_t)(MAXL + 1), INF);

    // For interval (p,q) the pair loops below only care about the splits that
    // actually produced something, so each endpoint keeps a sorted list of the
    // non-empty intervals that touch it:  rowList[l] = {m : dp[l][m] != 0},
    // colList[r] = {m : dp[m][r] != 0}.  Sparse instances then skip almost all
    // of the L^3 splits, dense ones still break early on saturation.
    static int rowList[MAXL + 1][MAXL + 1];
    static int colList[MAXL + 1][MAXL + 1];
    static int rowCnt[MAXL + 1];
    static int colCnt[MAXL + 1];

    char buf[MAXL];
    char out[16];

    for (int q = 0; q < k; ++q) {
        std::memset(buf, 0, sizeof(buf));
        if (std::scanf("%104s", buf) != 1) break;
        int L = (int)std::strlen(buf);
        if (L <= 0 || L >= MAXL) { std::fputs("NIE\n", stdout); continue; }

        const int W = L + 1;
        std::memset(&dp[0], 0, sizeof(uint32_t) * (size_t)W * (size_t)W);
        for (int i = 0; i <= L; ++i) { rowCnt[i] = 0; colCnt[i] = 0; }
        for (int i = 0; i < L; ++i) {
            int c = buf[i] - 'A';
            if (c < 0 || c >= ALPHA) c = 0;              // defensive; input is A-Z
            dp[(size_t)i * W + (size_t)(i + 1)] = (1u << c);
            rowList[i][rowCnt[i]++] = i + 1;
            colList[i + 1][colCnt[i + 1]++] = i;
        }

        for (int len = 2; len <= L; ++len) {
            for (int l = 0; l + len <= L; ++l) {
                int r = l + len;
                const size_t rowL = (size_t)l * W;
                uint32_t res = 0;
                const int span = r - l - 1;          // number of possible splits
                if (rowCnt[l] >= span && colCnt[r] >= span) {
                    // dense: walk the split range directly, it is the cheapest
                    const uint32_t *pl = &dp[rowL + (size_t)(l + 1)];
                    const uint32_t *prs = &dp[(size_t)(l + 1) * W + (size_t)r];
                    for (int m = l + 1; m < r; ++m, ++pl, prs += W) {
                        uint32_t m1 = *pl;           // letters deriving T[l..m)
                        if (!m1) continue;
                        uint32_t m2 = *prs;          // letters deriving T[m..r)
                        if (!m2) continue;
                        res |= combine(m1, m2);
                        if (res == FULL) break;      // saturated: cannot grow
                    }
                } else if (rowCnt[l] <= colCnt[r]) {
                    // sparse: only the splits whose left part is non-empty
                    const int *lst = rowList[l];
                    for (int idx = 0; idx < rowCnt[l]; ++idx) {
                        int m = lst[idx];
                        if (m <= l || m >= r) continue;
                        uint32_t m2 = dp[(size_t)m * W + (size_t)r];
                        if (!m2) continue;
                        res |= combine(dp[rowL + (size_t)m], m2);
                        if (res == FULL) break;
                    }
                } else {
                    const int *lst = colList[r];
                    for (int idx = 0; idx < colCnt[r]; ++idx) {
                        int m = lst[idx];
                        if (m <= l || m >= r) continue;
                        uint32_t m1 = dp[rowL + (size_t)m];
                        if (!m1) continue;
                        res |= combine(m1, dp[(size_t)m * W + (size_t)r]);
                        if (res == FULL) break;
                    }
                }
                dp[rowL + (size_t)r] = res;
                if (res) {
                    rowList[l][rowCnt[l]++] = r;
                    colList[r][colCnt[r]++] = l;
                }
            }
        }

        // Shortest chain of S-pieces covering the whole string.
        for (int i = 0; i <= L; ++i) best[i] = INF;
        best[0] = 0;
        for (int r = 1; r <= L; ++r) {
            int cur = INF;
            for (int l = 0; l < r; ++l) {
                if (best[l] >= INF) continue;
                if (dp[(size_t)l * W + (size_t)r] & SBIT) {
                    if (best[l] + 1 < cur) cur = best[l] + 1;
                }
            }
            best[r] = cur;
        }

        if (best[L] >= INF) {
            out[0] = 'N'; out[1] = 'I'; out[2] = 'E'; out[3] = '\n';
            std::fwrite(out, 1, 4, stdout);
        } else {
            int v = best[L], len = 0;
            do { out[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            for (int i = 0; i < len / 2; ++i) {
                char t = out[i]; out[i] = out[len - 1 - i]; out[len - 1 - i] = t;
            }
            out[len++] = '\n';
            std::fwrite(out, 1, (size_t)len, stdout);
        }
    }

    return 0;
}
