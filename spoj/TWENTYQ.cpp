/* TWENTYQ - Twenty Questions
   Minimax decision tree depth over boolean feature vectors.
   State: (askedMask, candidate set as two 64-bit words).
*/
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <unordered_map>
using namespace std;

static int m, n;
static unsigned int feat[128];

struct Key {
    unsigned long long lo, hi;
    int mask;
    bool operator==(const Key &o) const { return lo == o.lo && hi == o.hi && mask == o.mask; }
};
struct KH {
    size_t operator()(const Key &k) const {
        unsigned long long h = k.lo * 1000003ULL + k.hi * 999983ULL + (unsigned long long)k.mask * 31ULL;
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33;
        return (size_t)h;
    }
};
static unordered_map<Key, int, KH> memo;

static int popcnt2(unsigned long long lo, unsigned long long hi) {
    return __builtin_popcountll(lo) + __builtin_popcountll(hi);
}

static int solve(int mask, unsigned long long lo, unsigned long long hi) {
    if (popcnt2(lo, hi) <= 1) return 0;
    Key k; k.lo = lo; k.hi = hi; k.mask = mask;
    unordered_map<Key, int, KH>::iterator it = memo.find(k);
    if (it != memo.end()) return it->second;
    int best = 1000;
    for (int f = 0; f < m; f++) {
        if (mask & (1u << f)) continue;
        unsigned long long a0 = 0, a1 = 0, b0 = 0, b1 = 0;
        unsigned long long x = lo, y = hi;
        /* split candidates of the low word */
        while (x) {
            int b = __builtin_ctzll(x);
            x &= x - 1;
            if (feat[b] >> f & 1u) a1 |= 1ULL << b; else a0 |= 1ULL << b;
        }
        while (y) {
            int b = __builtin_ctzll(y);
            y &= y - 1;
            int id = b + 64;
            if (feat[id] >> f & 1u) b1 |= 1ULL << b; else b0 |= 1ULL << b;
        }
        unsigned long long l0 = a0, h0 = b0, l1 = a1, h1 = b1;
        if (popcnt2(l0, h0) == 0 || popcnt2(l1, h1) == 0) continue;
        int v = 1 + max(solve(mask | (1u << f), l0, h0), solve(mask | (1u << f), l1, h1));
        if (v < best) best = v;
    }
    if (best == 1000) best = 0;
    memo[k] = best;
    return best;
}

int main() {
    char s[64];
    static char line[8192];
    while (true) {
        if (scanf("%d %d", &m, &n) != 2) break;
        if (m == 0 && n == 0) break;
        fgets(line, sizeof line, stdin);
        memo.clear();
        for (int i = 0; i < n; i++) {
            if (!fgets(line, sizeof line, stdin)) line[0] = 0;
            unsigned int v = 0;
            int got = 0;
            for (int p = 0; line[p] && got < m; p++) {
                char ch = line[p];
                if (ch == '1') { v |= (1u << got); got++; }
                else if (ch == '0') { got++; }
            }
            feat[i] = v;
        }
        unsigned long long lo = 0, hi = 0;
        for (int i = 0; i < n; i++) {
            if (i < 64) lo |= 1ULL << i; else hi |= 1ULL << (i - 64);
        }
        printf("%d\n", solve(0, lo, hi));
    }
    return 0;
}
