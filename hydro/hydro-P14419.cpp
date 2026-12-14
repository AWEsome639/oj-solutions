// Hydro luogu-P14419 / JOI 2014 "Growing Vegetables is Fun".
// Minimum number of adjacent swaps that make the height sequence cannot
// contain an element strictly lower than both a left and a right element.
//
// Derivation
// ----------
// 1. A layout is valid iff it is unimodal: non-decreasing up to some peak
//    and non-increasing afterwards.  If a prefix rises, then drops, then
//    rises again, the valley element has a taller element on each side.
//    Conversely, in a unimodal layout every element has all taller
//    elements on one side only.
// 2. Every unimodal layout is exactly "left part sorted ascending" +
//    "right part sorted descending" (split the sequence at the peak), and
//    every such assignment is unimodal: at the junction the sequence may
//    still rise into the first right element, then the right part only
//    falls, so the layout never drops and rises again.
// 3. Look at the smallest value still unprocessed.  In any unimodal
//    layout the positions it may occupy are the two ends of the block
//    still available: an interior minimum would need a taller element on
//    at least one side, and even one taller element kills it.  Sending it
//    to the left end forces it to swap with every alive element on its
//    left; sending it to the right end forces it to swap with every alive
//    element on its right.  Both counts are fixed, independent of any
//    later choice, so pay min(left, right).  Removing it leaves the very
//    same problem on the remaining elements (the taller ones are now
//    outside), so the greedy follows by induction.
// 4. Equal heights are handled as one group.  Two equal elements never
//    need to cross: keeping their original order is always optimal.  The
//    i-th element of a group (positions ascending, 0-based) therefore
//    must not pay for the i same-group elements on its left nor for the
//    k-1-i on its right, so those are subtracted from the alive counts.
//    As i grows, left only grows and right only shrinks, hence taking
//    min(tl, tr) element-wise splits the group into a prefix that goes
//    left and a suffix that goes right, which is precisely the swap-free
//    order-preserving split.
// 5. Complexity: O(n log n) time with a Fenwick tree over alive
//    positions, O(n) memory.  The answer is at most n*(n-1)/2 ~ 4.5e10,
//    so it must be stored in a 64-bit integer.
//
// Standard input / standard output only, C++14.

#include <cstdio>
#include <vector>
#include <algorithm>

static char ibuf[1 << 20];
static int ipos = 0;
static int ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static int readInt() {
    int c = gc();
    int x = 0;
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = readInt();
    if (n <= 0) {
        printf("0\n");
        return 0;
    }
    std::vector<int> h(n);
    for (int i = 0; i < n; ++i) h[i] = readInt();

    // Process positions by increasing height, ties by increasing position.
    std::vector<int> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = i;
    std::sort(ord.begin(), ord.end(), [&h](int a, int b) {
        if (h[a] != h[b]) return h[a] < h[b];
        return a < b;
    });

    // Fenwick tree over alive positions (1-based inside the tree).  Every
    // position starts alive, so the tree of all ones satisfies
    // bit[i] = lowbit(i).
    std::vector<int> bit(n + 1);
    for (int i = 1; i <= n; ++i) bit[i] = i & -i;

    auto prefix = [&bit](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    };
    auto update = [&bit, n](int i, int v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    };

    long long ans = 0;
    int alive = n;

    for (int a = 0; a < n; ) {
        int b = a;
        while (b < n && h[ord[b]] == h[ord[a]]) ++b;
        int k = b - a;

        for (int i = 0; i < k; ++i) {
            int p = ord[a + i];                 // 0-based position
            int left = prefix(p);               // alive strictly on the left
            int right = alive - prefix(p + 1);  // alive strictly on the right
            int tl = left - i;                  // drop same-group on the left
            int tr = right - (k - 1 - i);       // drop same-group on the right
            ans += tl < tr ? tl : tr;
        }

        // Remove the whole group only after all of its members were priced,
        // so that min(tl, tr) can see the whole group consistently.
        for (int i = a; i < b; ++i) update(ord[i] + 1, -1);
        alive -= k;
        a = b;
    }

    printf("%lld\n", ans);
    return 0;
}
