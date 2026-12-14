#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj-P4236 JOIOJI
 * Find the longest contiguous substring in which 'J', 'O', 'I' occur
 * exactly the same number of times.
 *
 * Prefix counts (cJ, cO, cI). A substring s[l+1..r] is balanced iff the
 * difference vector (cO-cJ, cI-cJ) of prefix r equals that of prefix l.
 * So for every prefix position record the FIRST position with that vector;
 * answer = max over r of (r - first[r]).
 *
 * The pair of differences is packed into one long long key and stored in a
 * hand written open addressing table (fully deterministic, no randomized
 * hashing overhead).
 *
 * Time  O(n)
 * Space O(n)
 */

static const int MAXN = 400005;
static char s[MAXN];

static const int CAP = 1 << 20;      /* 1048576 slots, load <= 0.2 for n <= 2e5 */
static const int MASK = CAP - 1;
static long long hk[CAP];
static int hv[CAP];

static inline unsigned hsh(unsigned long long k) {
    k *= 0x9E3779B97F4A7C15ULL;
    k ^= k >> 29;
    k *= 0xBF58476D1CE4E5B9ULL;
    k ^= k >> 32;
    return (unsigned)k & (unsigned)MASK;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;      /* empty input / EOF: exit quietly */
    if (n <= 0) { printf("0\n"); return 0; }
    if (scanf("%s", s) != 1) { printf("0\n"); return 0; }

    int len = (int)strlen(s);
    if (len > n) len = n;
    if (len > MAXN - 2) len = MAXN - 2;

    memset(hk, 0xFF, sizeof(hk));            /* 0xFF pattern == -1, marks empty slot */

    const long long OFF = 1000001LL;
    const long long MUL = 2000003LL;
    long long cJ = 0, cO = 0, cI = 0;
    int ans = 0;

    {   /* prefix position 0: difference vector (0,0) appears first at 0 */
        long long key = OFF * MUL + OFF;
        unsigned p = hsh((unsigned long long)key);
        while (hk[p] != -1 && hk[p] != key) p = (p + 1) & MASK;
        hk[p] = key;
        hv[p] = 0;
    }

    for (int i = 1; i <= len; ++i) {
        char c = s[i - 1];
        if (c == 'J') ++cJ;
        else if (c == 'O') ++cO;
        else if (c == 'I') ++cI;
        /* any other character is neutral; input guarantees only J/O/I */
        long long key = (cO - cJ + OFF) * MUL + (cI - cJ + OFF);
        unsigned p = hsh((unsigned long long)key);
        while (hk[p] != -1 && hk[p] != key) p = (p + 1) & MASK;
        if (hk[p] == -1) {          /* first occurrence: remember position */
            hk[p] = key;
            hv[p] = i;
        } else {                    /* seen before: substring starts there */
            int d = i - hv[p];
            if (d > ans) ans = d;
        }
    }

    printf("%d\n", ans);
    return 0;
}
