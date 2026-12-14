// Hydro 14450 / luogu P10506 "Magic Beads" -- Sprague-Grundy
//
// PROBLEM
//   n piles, pile sizes a_i.  A move: take one pile of size p > 1, let
//   D(p) = {b : b | p, b < p} be its proper divisors (m of them), replace
//   that pile by one pile per element of D(p), then delete ONE of those m
//   new piles (the mover picks which).  A player who has to move while every
//   pile has exactly 1 bead loses.  Both play optimally, Freda moves first.
//   Print "freda" if the first player wins, otherwise "rainbow".
//
// DERIVATION
//   1. Piles never interact: a move touches exactly one pile, so the whole
//      position is a disjoint sum of independent one-pile games and its value
//      is the XOR of the components' Grundy numbers.
//   2. Let g(p) be the Grundy number of a single pile of size p.
//      g(1) = 0, because the pile can no longer be moved and the position
//      "no movable pile" is a loss for the player to move.
//   3. For p > 1 the mover chooses which proper divisor d to throw away, so
//      the component becomes the multiset D(p) \ {d}.  Those piles are again
//      independent, hence that option is worth
//          XOR_{b in D(p), b != d} g(b)  =  X(p) ^ g(d),
//      where X(p) = XOR_{b in D(p)} g(b) is a constant per p.
//      Therefore
//          g(p) = mex{ X(p) ^ g(d) : d in D(p) }.
//   4. Every b in D(p) satisfies b < p (proper divisor <= p/2), so the DP
//      over p = 2..MAX is well founded; only g of smaller values is used.
//   5. Special case p = 2: D(2) = {1}, X = g(1) = 0, the only option value
//      is 0 (the component disappears), so g(2) = mex{0} = 1.
//   6. Answer: Freda wins iff XOR_i g(a_i) != 0.
//
// COMPLEXITY
//   Precomputation: O(MAX * sqrt(MAX)) for the divisor enumeration, i.e.
//   ~3.2e4 operations for MAX = 1000.  Per test case O(n).
//   Memory: O(MAX).
//
// Input: several test cases until EOF, each "n" then n integers (1 <= a_i <= 1000).

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

static const int MAXV = 1000;

int g[MAXV + 1];

// Build g[0..MAXV].  g[1] stays 0 by the ground rule of the game.
static void build() {
    memset(g, 0, sizeof(g));
    vector<int> divs;
    divs.reserve(64);
    bool seen[80];
    for (int p = 2; p <= MAXV; ++p) {
        divs.clear();
        // proper divisors of p: all d | p with d < p  (d = 1 always qualifies)
        for (int d = 1; (long long)d * d <= p; ++d) {
            if (p % d == 0) {
                divs.push_back(d);              // d < p  (d*d <= p and p >= 2)
                int e = p / d;
                if (e != d && e < p) divs.push_back(e);
            }
        }
        int x = 0;
        for (size_t i = 0; i < divs.size(); ++i) x ^= g[divs[i]];
        memset(seen, 0, sizeof(seen));
        for (size_t i = 0; i < divs.size(); ++i) {
            int v = x ^ g[divs[i]];
            if (v < (int)sizeof(seen)) seen[v] = true;
        }
        int m = 0;
        while (m < (int)sizeof(seen) && seen[m]) ++m;
        g[p] = m;                               // mex of the option values
    }
}

static char buf[1 << 16];
static int bufLen = 0, bufPos = 0;

// The buffer may end in the middle of a token, so both loops refill it
// instead of assuming the whole number is already in memory.
static inline int readInt() {
    for (;;) {                                  // skip separators
        if (bufPos == bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) return -1;         // EOF
        }
        char c = buf[bufPos];
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') { ++bufPos; continue; }
        break;
    }
    int v = 0;
    for (;;) {                                  // digits, refilling as needed
        if (bufPos == bufLen) {
            bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
            bufPos = 0;
            if (bufLen <= 0) break;             // EOF ends the number
        }
        char c = buf[bufPos];
        if (c < '0' || c > '9') break;
        v = v * 10 + (c - '0');
        ++bufPos;
    }
    return v;
}

int main() {
    build();
    int n;
    while ((n = readInt()) >= 0) {
        int x = 0;
        for (int i = 0; i < n; ++i) {
            int a = readInt();
            if (a < 0) break;
            x ^= g[a];                          // XOR of the components
        }
        fputs(x ? "freda\n" : "rainbow\n", stdout);
    }
    return 0;
}
