// BZOJ 4278 / Luogu P8023 [ONTAK2015] Tasowanie
//
// Given two integer sequences A and B, merge them (keeping the internal order
// of each) so that the resulting sequence T is lexicographically smallest.
//
// Greedy: while both sequences are non-empty, compare the remaining suffixes
// A[i..] and B[j..] and take the first element of the smaller one.  A virtual
// +inf terminator is appended after each sequence, so a proper prefix counts
// as larger (it hits +inf first).  If the suffixes are equal, either choice
// gives the same result.
//
// Correctness sketch (exchange argument): let S_A = A[i..], S_B = B[j..] and
// S_A < S_B.  In any merge starting with B[j], either B[j] > A[i] (moving
// A[i] to the front strictly improves the result), or the heads are equal and
// the argument repeats on the tails.  The +inf terminator makes the prefix
// case follow from the same comparison, so taking from the smaller suffix is
// never worse.
//
// Suffix comparison: double rolling hash (two independent 64-bit bases) plus
// binary search on the longest common prefix.  A random runtime base makes
// precomputed anti-hash tests harmless.  Total O((n+m) log(n+m)).
//
// C++14, scanf/printf only, no hand-written fread.

#include <cstdio>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <chrono>

typedef unsigned long long ull;

static int n, m;
static std::vector<int> a, b;

static std::vector<ull> ha1, ha2, hb1, hb2, pw1, pw2;

static ull splitmix64(ull x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline bool equal(int i, int j, int len) {
    ull x1 = ha1[i + len] - ha1[i] * pw1[len];
    ull y1 = hb1[j + len] - hb1[j] * pw1[len];
    if (x1 != y1) return false;
    ull x2 = ha2[i + len] - ha2[i] * pw2[len];
    ull y2 = hb2[j + len] - hb2[j] * pw2[len];
    return x2 == y2;
}

// Longest common prefix of A[i..] and B[j..], capped by the shorter suffix.
static inline int lcp(int i, int j) {
    int lim = std::min(n - i, m - j);
    int lo = 0, hi = lim + 1;  // hash(lo) is true, hash(hi) is unknown/false
    while (hi - lo > 1) {
        int mid = (lo + hi) >> 1;
        if (equal(i, j, mid)) lo = mid;
        else hi = mid;
    }
    return lo;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    a.resize(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    if (scanf("%d", &m) != 1) return 0;
    b.resize(m);
    for (int i = 0; i < m; ++i) scanf("%d", &b[i]);

    int total = n + m;
    ha1.assign(n + 1, 0); ha2.assign(n + 1, 0);
    hb1.assign(m + 1, 0); hb2.assign(m + 1, 0);
    pw1.assign(total + 1, 1); pw2.assign(total + 1, 1);

    ull seed = (ull)std::chrono::steady_clock::now().time_since_epoch().count();
    ull base1 = splitmix64(seed) | 1ULL;
    ull base2 = splitmix64(seed ^ 0x123456789abcdef0ULL) | 1ULL;
    if (base1 < 257) base1 += 257;
    if (base2 < 257) base2 += 257;

    for (int i = 0; i < n; ++i) {
        ha1[i + 1] = ha1[i] * base1 + (ull)a[i] + 1;
        ha2[i + 1] = ha2[i] * base2 + (ull)a[i] + 1;
    }
    for (int i = 0; i < m; ++i) {
        hb1[i + 1] = hb1[i] * base1 + (ull)b[i] + 1;
        hb2[i + 1] = hb2[i] * base2 + (ull)b[i] + 1;
    }
    for (int i = 1; i <= total; ++i) {
        pw1[i] = pw1[i - 1] * base1;
        pw2[i] = pw2[i - 1] * base2;
    }

    std::vector<int> out;
    out.reserve(total);
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (a[i] != b[j]) {
            if (a[i] < b[j]) out.push_back(a[i++]);
            else out.push_back(b[j++]);
            continue;
        }
        int L = lcp(i, j);
        int ra = n - i, rb = m - j;
        if (L == std::min(ra, rb)) {
            // One suffix is a proper prefix of the other.  The comparison
            // uses a virtual terminator larger than every value, so the
            // longer suffix is the smaller one (the shorter one hits +inf).
            if (ra >= rb) out.push_back(a[i++]);
            else out.push_back(b[j++]);
        } else {
            if (a[i + L] < b[j + L]) out.push_back(a[i++]);
            else out.push_back(b[j++]);
        }
    }
    while (i < n) out.push_back(a[i++]);
    while (j < m) out.push_back(b[j++]);

    for (int k = 0; k < total; ++k) {
        if (k) putchar(' ');
        int v = out[k];
        char buf[16];
        int len = 0;
        if (v == 0) buf[len++] = '0';
        while (v > 0) {
            buf[len++] = char('0' + v % 10);
            v /= 10;
        }
        while (len > 0) putchar(buf[--len]);
    }
    putchar('\n');
    return 0;
}
