// LOJ #2427 「POI2010」珍珠项链 Beads
// (LOJ #10039 is a closed redirect: "题目详见 LOJ #2427，本题关闭提交")
//
// n <= 2e5, 1 <= a_i <= n.  For each k in [1,n]: split into consecutive blocks
// of exactly k beads; if n % k != 0 the final short block is discarded; count
// the number of DISTINCT blocks, where a block and its reversal are considered
// equal.  Output the maximum count, how many k reach it, and those k (ascending).
//
// Key observation: the total number of blocks over all k is
//     sum_{k=1..n} floor(n/k) = O(n log n)  (~2.4e6 for n = 2e5),
// so every k can be processed explicitly.  For each block we only need a
// canonical fingerprint of (content up to reversal): the lexicographic minimum
// of (forward hash, reverse hash).  Three independent rolling hashes with
// run-time random bases make false equality practically impossible.
//
// Per k we sort the fingerprints and count runs -> #distinct of that k.

#include <cstdio>
#include <cstdint>
#include <algorithm>
#include <random>
#include <chrono>

typedef unsigned long long u64;
typedef unsigned int u32;

static const int MAXN = 200005;

static const u64 MOD1 = 1000000007ULL;
static const u64 MOD2 = 1000000009ULL;

static int n;
static int a[MAXN];

static u32 pw1[MAXN], pw2[MAXN];
static u32 h1f[MAXN], h1r[MAXN];
static u32 h2f[MAXN], h2r[MAXN];
static u64 pw3[MAXN];
static u64 h3f[MAXN], h3r[MAXN];

struct Key {
    u64 lo;  /* (h1 << 32) | h2 : two primes, each < 2^30 */
    u64 hi;  /* hash modulo 2^64 */
};

static Key buf[MAXN];
static int ansK[MAXN];

static bool keyLess(const Key &x, const Key &y) {
    if (x.lo != y.lo) return x.lo < y.lo;
    return x.hi < y.hi;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }

    /* ---- run-time random bases (data on LOJ is fixed; random base kills
       malicious anti-hash cases) ---- */
    u64 seed = (u64)std::chrono::steady_clock::now().time_since_epoch().count();
    seed ^= (u64)(size_t)&seed;
    std::mt19937_64 rng(seed);
    u64 b1 = rng() % (MOD1 - 1000ULL) + 1000ULL;
    u64 b2 = rng() % (MOD2 - 1000ULL) + 1000ULL;
    u64 b3 = rng() | 1ULL;   /* odd base for mod 2^64 */

    /* ---- prefix hashes of a (forward) ---- */
    pw1[0] = pw2[0] = 1;
    pw3[0] = 1;
    h1f[0] = h2f[0] = 0;
    h3f[0] = 0;
    for (int i = 1; i <= n; i++) {
        u64 v = (u64)a[i - 1];
        pw1[i] = (u32)((u64)pw1[i - 1] * b1 % MOD1);
        pw2[i] = (u32)((u64)pw2[i - 1] * b2 % MOD2);
        pw3[i] = pw3[i - 1] * b3;
        h1f[i] = (u32)(((u64)h1f[i - 1] * b1 + v) % MOD1);
        h2f[i] = (u32)(((u64)h2f[i - 1] * b2 + v) % MOD2);
        h3f[i] = h3f[i - 1] * b3 + v;
    }

    /* ---- prefix hashes of reversed a ---- */
    h1r[0] = h2r[0] = 0;
    h3r[0] = 0;
    for (int i = 1; i <= n; i++) {
        u64 v = (u64)a[n - i];
        h1r[i] = (u32)(((u64)h1r[i - 1] * b1 + v) % MOD1);
        h2r[i] = (u32)(((u64)h2r[i - 1] * b2 + v) % MOD2);
        h3r[i] = h3r[i - 1] * b3 + v;
    }

    int best = -1;
    int nk = 0;

    for (int k = 1; k <= n; k++) {
        int m = n / k;                    /* number of complete blocks */
        int distinct;

        if (m == 1) {
            /* only one block exists: exactly one distinct block */
            distinct = 1;
        } else {
            for (int j = 0; j < m; j++) {
                int l = j * k;
                int rstart = n - l - k;   /* reverse block lives in rev[rstart, rstart+k) */

                /* forward hashes of a[l, l+k) */
                u64 f1 = (h1f[l + k] + MOD1 - (u64)h1f[l] * pw1[k] % MOD1) % MOD1;
                u64 f2 = (h2f[l + k] + MOD2 - (u64)h2f[l] * pw2[k] % MOD2) % MOD2;
                u64 f3 = h3f[l + k] - h3f[l] * pw3[k];

                /* hashes of the reversed block */
                u64 r1 = (h1r[n - l] + MOD1 - (u64)h1r[rstart] * pw1[k] % MOD1) % MOD1;
                u64 r2 = (h2r[n - l] + MOD2 - (u64)h2r[rstart] * pw2[k] % MOD2) % MOD2;
                u64 r3 = h3r[n - l] - h3r[rstart] * pw3[k];

                /* canonical = lexicographic minimum of the two orientations */
                bool useF;
                if (f1 != r1) useF = (f1 < r1);
                else if (f2 != r2) useF = (f2 < r2);
                else useF = (f3 <= r3);

                u64 c1 = useF ? f1 : r1;
                u64 c2 = useF ? f2 : r2;
                u64 c3 = useF ? f3 : r3;

                buf[j].lo = (c1 << 32) | c2;
                buf[j].hi = c3;
            }

            std::sort(buf, buf + m, keyLess);

            distinct = 1;
            for (int j = 1; j < m; j++) {
                if (keyLess(buf[j - 1], buf[j])) distinct++;
            }
        }

        if (distinct > best) {
            best = distinct;
            nk = 0;
            ansK[nk++] = k;
        } else if (distinct == best) {
            ansK[nk++] = k;
        }
    }

    printf("%d %d\n", best, nk);
    for (int i = 0; i < nk; i++) {
        printf("%d%c", ansK[i], (i + 1 == nk) ? '\n' : ' ');
    }
    return 0;
}
