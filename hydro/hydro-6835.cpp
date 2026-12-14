// Hydro problem id 6835 = luogu P2801 "The Leader's Magic" (jiao zhu de mo fa)
//
// Input:
//   n q
//   a[1..n]
//   q operations, each one of
//     M L R W : add W to every a[i] with L <= i <= R
//     A L R C : output how many i in [L,R] satisfy a[i] >= C
// Constraints: n <= 1e6, q <= 3000, 1 <= W <= 1000, 1 <= C <= 1e9.
//
// Algorithm: sqrt decomposition with per-block lazy tag and sorted snapshot.
//
//   Let B = floor(sqrt(n)) and nb = ceil(n / B).
//   For block b (elements [b*B, min(n,(b+1)*B)) we store
//     lazy[b]   : a pending value that has been added to the whole block
//                 but is not pushed into a[] yet;
//     sorted[b] : the current raw values a[i] of the block (lazy excluded),
//                 kept in non-decreasing order.
//   Invariant: true value of element i is a[i] + lazy[block(i)].
//
//   Range add [L,R] += W:
//     - left partial block and right partial block: add W directly to a[i]
//       and rebuild their sorted[] arrays;
//     - every block fully inside (L,R): lazy[b] += W, O(1) each.
//   Range count [L,R] >= C:
//     - left/right partial blocks: scan cells, test a[i]+lazy[b] >= C;
//     - full inner blocks: need a[i] >= C - lazy[b], which is
//       size - lower_bound(sorted[b], C - lazy[b]).
//
//   Cost per operation: O(B log B) for the two partial blocks (rebuild on
//   updates / linear scan on queries) plus O((n/B) log B) for the inner
//   blocks, so O(sqrt(n) log n) with B ~ sqrt(n); memory O(n).
//
//   For n = 1e6: B = 1000, nb = 1000; one count touches ~1000 sorted blocks
//   (10 comparisons each) + 2000 edge cells, so q=3000 is comfortable.
//   All values fit in 64-bit (max ~ 1000 + 3000*1000 = 3.1e6).
//
// Only standard I/O is used (fread on stdin, fwrite on stdout).

#include <bits/stdc++.h>
using namespace std;

// ---------- fast input ----------
static const int IBUF = 1 << 16;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(long long &x) {
    int c = gc();
    while (c != EOF && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}

// Returns 'A' or 'M'; skips whitespace / any other bytes.
static inline int readOp() {
    int c = gc();
    while (c != EOF && c != 'A' && c != 'M') c = gc();
    return c;
}

int main() {
    long long n, q;
    if (!readInt(n) || !readInt(q)) return 0;

    vector<long long> a((size_t)n);
    for (long long i = 0; i < n; i++) readInt(a[(size_t)i]);

    int B = (int)(sqrt((double)n));
    if (B < 1) B = 1;
    int nb = (int)((n + B - 1) / B);

    vector<vector<long long> > srt((size_t)nb);
    vector<long long> lazy((size_t)nb, 0);

    // Build initial sorted blocks.
    for (int b = 0; b < nb; b++) {
        long long l = (long long)b * B;
        long long r = min(n, l + B);
        srt[b].assign(a.begin() + (size_t)l, a.begin() + (size_t)r);
        sort(srt[b].begin(), srt[b].end());
    }

    // Rebuild sorted[] of block b from the current raw values.
    auto rebuild = [&](int b) {
        long long l = (long long)b * B;
        long long r = min(n, l + B);
        for (long long i = l; i < r; i++) srt[b][(size_t)(i - l)] = a[(size_t)i];
        sort(srt[b].begin(), srt[b].end());
    };

    auto rangeAdd = [&](long long L, long long R, long long w) {
        // L, R are 0-based inclusive.
        int bl = (int)(L / B);
        int br = (int)(R / B);
        if (bl == br) {
            for (long long i = L; i <= R; i++) a[(size_t)i] += w;
            rebuild(bl);
            return;
        }
        long long leftEnd = (long long)(bl + 1) * B;   // [L, leftEnd)
        for (long long i = L; i < leftEnd; i++) a[(size_t)i] += w;
        rebuild(bl);
        long long rightBegin = (long long)br * B;      // [rightBegin, R]
        for (long long i = rightBegin; i <= R; i++) a[(size_t)i] += w;
        rebuild(br);
        for (int b = bl + 1; b < br; b++) lazy[(size_t)b] += w;
    };

    auto rangeCount = [&](long long L, long long R, long long c) -> long long {
        // L, R are 0-based inclusive; count a[i] >= c.
        int bl = (int)(L / B);
        int br = (int)(R / B);
        long long ans = 0;
        if (bl == br) {
            long long lb = lazy[(size_t)bl];
            for (long long i = L; i <= R; i++)
                if (a[(size_t)i] + lb >= c) ans++;
            return ans;
        }
        long long lbLeft = lazy[(size_t)bl];
        long long leftEnd = (long long)(bl + 1) * B;
        for (long long i = L; i < leftEnd; i++)
            if (a[(size_t)i] + lbLeft >= c) ans++;
        long long lbRight = lazy[(size_t)br];
        long long rightBegin = (long long)br * B;
        for (long long i = rightBegin; i <= R; i++)
            if (a[(size_t)i] + lbRight >= c) ans++;
        for (int b = bl + 1; b < br; b++) {
            long long need = c - lazy[(size_t)b];
            ans += (long long)(srt[b].end() -
                               lower_bound(srt[b].begin(), srt[b].end(), need));
        }
        return ans;
    };

    string out;
    out.reserve((size_t)q * 8 + 16);

    for (long long k = 0; k < q; k++) {
        int op = readOp();
        if (op == EOF) break;
        long long L, R, x;
        if (!readInt(L) || !readInt(R) || !readInt(x)) break;
        // Convert to 0-based.
        if (op == 'M') {
            rangeAdd(L - 1, R - 1, x);
        } else {
            long long ans = rangeCount(L - 1, R - 1, x);
            out += to_string(ans);
            out += '\n';
        }
    }

    if (!out.empty()) fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
