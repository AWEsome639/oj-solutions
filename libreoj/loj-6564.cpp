// LibreOJ #6564 Longest Common Subsequence (LCS length only)
//
// n,m <= 70000, values 1..70000. Output the LCS length.
//
// Two algorithms are implemented; the program picks the cheaper one.
//
// A) Hunt-Szymanski, O((n + r) log L) where r = number of matching pairs
//    (i,j) with A[i] == B[j].  Good when r is small (this is exactly the
//    "random data" case: for uniform values r is about n*m/70000).
//    Invariant: thresh[k] = smallest position j in B such that some common
//    subsequence of length k ends at B[j] (using the processed prefix of A).
//    thresh is strictly increasing.  For each A[i], walk the positions j of
//    B with B[j] == A[i] in DECREASING order (so one A[i] cannot be used
//    twice), binary-search the first k with thresh[k] >= j and set
//    thresh[k] = j (or append a new length).
//
// B) Bit-parallel LCS, O(n*m/64) time.  Let D be a bitset over positions of B
//    where bit j encodes a difference of the LCS DP row.  For every element c
//    of A let S[c] be the bitset of positions j with B[j] == c.  Then:
//        x = S[c] | D
//        y = (D << 1) | 1
//        D = x & ~(x - y)
//    and popcount(D) is the LCS length after all elements of A are processed.
//    (The identity is the bit-parallel form of the usual
//     LCS[i][j] = max(LCS[i-1][j], LCS[i][j-1], LCS[i-1][j-1]+1) row update;
//     y is the "+1" insertion point, and the subtraction marks the bits that
//     must be cleared.  It was checked against an O(n*m) DP by randomized
//     brute-force stress, see the notes file.)
//
// Which one: both algorithms always agree; the program estimates their work
// (r * log2(min(n,m)) for Hunt-Szymanski versus the number of 64-bit words for
// the bit-parallel loop) and runs the cheaper one.  The bitset keeps only
// masks for values on demand in a 512-slot LRU cache, so its memory is
// O(n + m + C*ceil(m/64)) words instead of "distinct values * m/64" words.
//
// Build: g++ -std=c++14 -O2 -Wall -Wextra

#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 70000;

static vector<char> g_in;
static size_t g_pos = 0, g_len = 0;

static void readAllInput() {
    const size_t CHUNK = 1u << 16;
    char buf[CHUNK];
    size_t n;
    while ((n = fread(buf, 1, CHUNK, stdin)) > 0)
        g_in.insert(g_in.end(), buf, buf + n);
    g_len = g_in.size();
}

static inline int nextInt() {
    while (g_pos < g_len && (g_in[g_pos] < '0' || g_in[g_pos] > '9') &&
           g_in[g_pos] != '-')
        ++g_pos;
    bool neg = false;
    if (g_pos < g_len && g_in[g_pos] == '-') {
        neg = true;
        ++g_pos;
    }
    int x = 0;
    while (g_pos < g_len && g_in[g_pos] >= '0' && g_in[g_pos] <= '9') {
        x = x * 10 + (g_in[g_pos] - '0');
        ++g_pos;
    }
    return neg ? -x : x;
}

// ---------- A) Hunt-Szymanski ----------
static int solveHuntSzymanski(const vector<int>& A, const vector<int>& B) {
    const int n = (int)A.size();
    const int m = (int)B.size();
    vector<vector<int>> pos(MAXV + 1);
    for (int j = 0; j < m; ++j) pos[B[j]].push_back(j);

    vector<int> thresh(m + 2, INT_MAX);
    thresh[0] = -1;
    int len = 0;
    for (int i = 0; i < n; ++i) {
        const vector<int>& v = pos[A[i]];
        for (int q = (int)v.size() - 1; q >= 0; --q) {
            int j = v[q];
            // first k in [1, len+1] with thresh[k] >= j; thresh[len+1] = INF
            int k = (int)(lower_bound(thresh.begin() + 1,
                                      thresh.begin() + len + 2, j) -
                          thresh.begin());
            if (k == len + 1) {
                ++len;
                thresh[k] = j;
            } else if (j < thresh[k]) {
                thresh[k] = j;
            }
        }
    }
    return len;
}

// ---------- B) bit-parallel LCS ----------
// S[c] (the bitset of positions of c in B) is rebuilt on demand and kept in a
// small LRU cache: a dense table would cost distinct-values * ceil(m/64) words
// (up to ~600 MB).  Rebuilding one mask costs one memset of W words plus one
// bit set per occurrence of c in B; with C slots, values that keep missing are
// at least C+1-way active, so their occurrence count is bounded by m/(C+1).
// Total: O(n*W) word writes for rebuilds and O(n*m/(C+1)) bit sets.
static int solveBitset(const vector<int>& A0, const vector<int>& B0) {
    vector<int> A = A0, B = B0;
    int n = (int)A.size(), m = (int)B.size();

    // Pick the orientation with fewer words to touch: n*ceil(m/64) vs m*ceil(n/64).
    long long cost1 = (long long)n * ((m + 63) / 64);
    long long cost2 = (long long)m * ((n + 63) / 64);
    if (cost2 < cost1) {
        swap(A, B);
        swap(n, m);
    }
    const int W = (m + 63) >> 6;

    vector<vector<int>> pos(MAXV + 1);
    for (int j = 0; j < m; ++j) pos[B[j]].push_back(j);

    const int C = 512;  // cache slots
    vector<uint64_t> cache((size_t)C * W, 0);
    vector<int> slotVal(C, -1), slotOf(MAXV + 1, -1);
    vector<long long> stamp(C, 0);
    long long tick = 0;

    vector<uint64_t> D(W, 0);
    for (int i = 0; i < n; ++i) {
        int v = A[i];
        if (pos[v].empty()) continue;  // S = 0: the row update is the identity
        int s = slotOf[v];
        if (s < 0) {
            // evict the least recently used slot
            int best = 0;
            for (int k = 1; k < C; ++k)
                if (stamp[k] < stamp[best]) best = k;
            s = best;
            if (slotVal[s] >= 0) slotOf[slotVal[s]] = -1;
            uint64_t* p = &cache[(size_t)s * W];
            memset(p, 0, (size_t)W * sizeof(uint64_t));
            const vector<int>& pv = pos[v];
            for (size_t q = 0; q < pv.size(); ++q) {
                int j = pv[q];
                p[j >> 6] |= 1ULL << (j & 63);
            }
            slotVal[s] = v;
            slotOf[v] = s;
        }
        stamp[s] = ++tick;
        const uint64_t* S = &cache[(size_t)s * W];

        uint64_t carry = 1, borrow = 0;
        for (int w = 0; w < W; ++w) {
            uint64_t d = D[w];
            uint64_t x = d | S[w];
            uint64_t y = (d << 1) | carry;
            carry = d >> 63;
            uint64_t sub = x - y;
            uint64_t t = sub - borrow;
            uint64_t nb = (uint64_t)(x < y) | (uint64_t)(sub < borrow);
            D[w] = x & ~t;
            borrow = nb;
        }
    }
    long long ans = 0;
    for (int w = 0; w < W; ++w) ans += __builtin_popcountll(D[w]);
    return (int)ans;
}

int main() {
    readAllInput();
    const int n = nextInt();
    const int m = nextInt();
    vector<int> A(n), B(m);
    for (int i = 0; i < n; ++i) A[i] = nextInt();
    for (int j = 0; j < m; ++j) B[j] = nextInt();

    // r = number of matching pairs (i,j): sum over values cntA*cntB <= n*m.
    vector<int> cntA(MAXV + 1, 0), cntB(MAXV + 1, 0);
    for (int x : A) ++cntA[x];
    for (int x : B) ++cntB[x];
    unsigned long long r = 0;
    for (int v = 1; v <= MAXV; ++v)
        r += (unsigned long long)cntA[v] * (unsigned long long)cntB[v];

    int ans;
#ifdef FORCE_HS
    ans = solveHuntSzymanski(A, B);
#elif defined(FORCE_BITSET)
    ans = solveBitset(A, B);
#else
    // Pick the algorithm by estimated work.  Hunt-Szymanski touches r matches,
    // each with a binary search of at most log2(min(n,m)) <= 17 steps.  The
    // bit-parallel loop touches min(n*ceil(m/64), m*ceil(n/64)) words.  Use the
    // bitset unless Hunt-Szymanski is clearly cheaper (it is the random-data
    // case: r ~ n*m/70000).
    unsigned long long hs_est = r * 17ULL;
    unsigned long long bit_est = (unsigned long long)min(
        (long long)n * ((m + 63) / 64), (long long)m * ((n + 63) / 64));
    if (r == 0)
        ans = 0;
    else if (hs_est * 2ULL <= bit_est)
        ans = solveHuntSzymanski(A, B);
    else
        ans = solveBitset(A, B);
#endif
    printf("%d\n", ans);
    return 0;
}
