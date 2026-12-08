// LOJ 3380 "CSP-S 2020" Zoo
//
// Why both previous drafts failed (FileError 0 each):
// judgeInfo.fileIo = {"inputFilename":"zoo.in","outputFilename":"zoo.out"},
// i.e. the judge feeds zoo.in and collects zoo.out.  Both old drafts read
// stdin / wrote stdout and never created zoo.out, so the judge reported
// FileError without even running the checker.  This draft adds the two
// freopen calls; the counting part is also restated and re-derived below.
//
// Model
// -----
// Let S be the set of bit positions p for which at least one kept animal has
// bit p set.  Let Q be the set of feeds that get bought:
//     Q = { q : some requirement (p,q) has p in S }.
// For a candidate new animal x the purchase list becomes
//     Q' = Q union { q : some requirement (p,q) has p in bits(x) }.
// Hence x is admissible iff every p set in x is "safe":
//     safe(p)  <=>  every requirement (p,q) has q in Q.
// The bits p with p in S are always safe (their q are in Q by definition).
// For p not in S, q in Q can still happen when the statement's distinct-q
// guarantee is violated and another requirement (p',q) with p' in S exists;
// the implementation below groups equal q, so it stays correct even then.
// All k - |unsafe| other bit positions are free, giving 2^(k-|unsafe|)
// admissible numbers; every kept animal is admissible, so subtract n.
//
// Bounds: n,m <= 1e6, k <= 64, c <= 1e8; the answer can be 2^64, so the
// count uses unsigned __int128 and is printed digit by digit.
//
// Complexity: O(n + m log m + k) time (the sort groups equal q), O(m) memory.

#include <algorithm>
#include <cstdio>
#include <vector>
using namespace std;

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

// Reads a non-negative integer.  Animal numbers can be 2^64 - 1, so the
// accumulator is unsigned long long; p, q, n, m fit in int.
static unsigned long long readU() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    unsigned long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (unsigned)(c - '0');
        c = gc();
    }
    return x;
}

int main() {
    // LOJ judges this problem as file IO.  The fopen probe keeps the same
    // binary usable for local stdin tests while still creating zoo.out when
    // the judge places zoo.in next to the executable.
    if (FILE *f = fopen("zoo.in", "r")) {
        fclose(f);
        freopen("zoo.in", "r", stdin);
        freopen("zoo.out", "w", stdout);
    }

    int n = (int)readU();
    int m = (int)readU();
    (void)readU();                      // c: number of feeds, not needed
    int k = (int)readU();

    unsigned long long mask = 0;
    for (int i = 0; i < n; i++) mask |= readU();

    // (q, p) pairs; sorted by q to decide which feeds are bought.
    vector<pair<int, int> > req(m);
    for (int j = 0; j < m; j++) {
        int p = (int)readU();
        int q = (int)readU();
        req[j] = make_pair(q, p);
    }
    sort(req.begin(), req.end());

    static bool bad[64];
    for (int p = 0; p < k; p++) bad[p] = false;

    for (int i = 0; i < m; ) {
        int j = i;
        bool bought = false;
        while (j < m && req[j].first == req[i].first) {
            int p = req[j].second;
            if (p >= 0 && p < k && ((mask >> p) & 1ULL) != 0) bought = true;
            j++;
        }
        if (!bought) {
            for (int t = i; t < j; t++) {
                int p = req[t].second;
                if (p >= 0 && p < k) bad[p] = true;
            }
        }
        i = j;
    }

    int freeBits = 0;
    for (int p = 0; p < k; p++) if (!bad[p]) freeBits++;

    unsigned __int128 all = 1;
    all <<= freeBits;                   // 2^freeBits, up to 2^64
    unsigned __int128 ans = all - (unsigned long long)n;

    char out[64];
    int len = 0;
    if (ans == 0) out[len++] = '0';
    while (ans > 0) {
        out[len++] = (char)('0' + (int)(ans % 10));
        ans /= 10;
    }
    for (int i = len - 1; i >= 0; i--) putchar(out[i]);
    putchar('\n');
    return 0;
}
