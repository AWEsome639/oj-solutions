// LibreOJ 10192 -- "Sawmill" (CEOI 2004), book version 5.6 exercise 5.
//
// PROBLEM
//   n trees stand on a straight downhill line. Tree i has weight w_i.
//   p_1 = 0, p_{i+1} = p_i + d_i, so d_i is the distance from tree i to tree
//   i+1, and d_n is the distance from tree n to the foot of the mountain.
//   One sawmill already exists at the foot, at position P = p_n + d_n. We
//   build exactly two more sawmills on the road. Wood only moves downhill, so
//   every tree is carried to the first sawmill at or below it. Minimize
//   sum(weight * distance).
//
// MODEL AND PROOF
//   1) In an optimal solution both new mills can be moved uphill to tree
//      positions without increasing the cost. Let a mill at position x serve
//      the contiguous block l..j (the trees that meet it before any other
//      mill). Its cost is sum_{i=l..j} w_i * (x - p_i), linear in x with
//      slope W_{l..j} > 0, so the cheapest x is the smallest feasible one,
//      namely x = p_j (tree j). This keeps the same served block because all
//      trees of the block are at or above tree j and the next mill is lower.
//      Repeat the argument for the second mill. Hence it is enough to choose
//      1 <= a < b <= n and place the mills at trees a and b.
//   2) With mills at a < b the assignment is forced:
//        trees 1..a     -> mill a
//        trees a+1..b   -> mill b
//        trees b+1..n   -> foot mill
//      (No tree can pass a mill that lies uphill of it.)
//   3) Prefix sums:
//        prefW[i]  = sum_{j<=i} w_j
//        prefWP[i] = sum_{j<=i} w_j * p_j
//      Cost of the upper part (trees 1..a carried to tree a):
//        A[a] = sum_{j<=a} w_j * (p_a - p_j) = p_a*prefW[a] - prefWP[a].
//      Cost of the middle part (trees a+1..b carried to tree b):
//        B[a][b] = p_b*(prefW[b]-prefW[a]) - (prefWP[b]-prefWP[a]).
//      Cost of the lower part (trees b+1..n carried to the foot):
//        bottom[k] = sum_{i>=k} w_i * (P - p_i),   bottom[n+1] = 0.
//      The task is to minimize, over all 1 <= a < b <= n,
//        A[a] + B[a][b] + bottom[b+1].
//   4) For a fixed b only the a-dependent terms matter:
//        A[a] + B[a][b]
//          = A[a] + p_b*(prefW[b]-prefW[a]) - (prefWP[b]-prefWP[a])
//          = [ p_b*prefW[b] - prefWP[b] ]
//            + [ (A[a] + prefWP[a]) - p_b*prefW[a] ].
//      Since A[a] + prefWP[a] = p_a*prefW[a], candidate a is the line
//        y = m*x + c,  m = -prefW[a],  c = p_a*prefW[a],
//      evaluated at x = p_b. The answer is
//        min_{2<=b<=n} ( p_b*prefW[b] - prefWP[b] + bottom[b+1]
//                        + min_{1<=a<b} ( -prefW[a]*p_b + p_a*prefW[a] ) ).
//   5) Convex hull trick, monotone form: prefW is strictly increasing because
//      w_i >= 1, so the slopes -prefW[a] are strictly decreasing; p_b is
//      non-decreasing because d_i >= 0, so the query points are
//      non-decreasing. A deque hull answers insertion and queries in
//      amortized O(1), hence O(n) overall.
//
// CORRECTNESS
//   (1) shows an optimal solution exists with mills at two tree positions.
//   (2) shows the cost of any pair (a,b) is exactly
//   A[a] + B[a][b] + bottom[b+1]. Step 4 rewrites that cost; the hull returns
//   the best a for every b, and scanning all b visits every feasible pair
//   (a,b), so the minimum over b is the global optimum.
//
// COMPLEXITY
//   O(n) time, O(n) memory.
//
// 64-BIT SAFETY
//   p_i, prefW[i] <= 2e9; prefWP[i], A[i] <= 4e18, so the parsed values and
//   the answer fit signed 64-bit. __int128 is used for hull cross products
//   and line evaluations: products there can reach ~1e28, well inside the
//   __int128 range.

#include <cstdio>
#include <cstring>

typedef long long ll;
typedef __int128 lll;

static const int MAXN = 200005;

static int n;
static ll wgt[MAXN];
static ll posv[MAXN + 1];    // posv[i] = position of tree i (posv[1] = 0)
static ll prefW[MAXN];
static ll prefWP[MAXN];
static ll bottomCost[MAXN + 1];

struct Line {
    lll m, c;
};

struct Hull {
    Line q[MAXN];
    int head, tail;

    void reset() {
        head = 0;
        tail = 0;
    }

    static lll value(const Line &l, lll x) {
        return l.m * x + l.c;
    }

    // Lines are inserted with strictly decreasing slopes.
    bool obsolete(const Line &a, const Line &b, const Line &c) const {
        // intersection(a,b) >= intersection(b,c)
        // (b.c-a.c)/(a.m-b.m) >= (c.c-b.c)/(b.m-c.m); denominators positive.
        return (b.c - a.c) * (b.m - c.m) >= (c.c - b.c) * (a.m - b.m);
    }

    void add(lll m, lll c) {
        Line nl;
        nl.m = m;
        nl.c = c;
        while (tail - head >= 2 && obsolete(q[tail - 2], q[tail - 1], nl)) --tail;
        q[tail++] = nl;
    }

    lll query(lll x) {
        while (tail - head >= 2 && value(q[head], x) >= value(q[head + 1], x)) ++head;
        return value(q[head], x);
    }
};

static Hull hull;

// Fast buffered integer reader (all input values are non-negative).
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static int readInt() {
    char c;
    for (;;) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return 0;
        }
        c = ibuf[ipos++];
        if (c > ' ') break;
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return v;
        }
        c = ibuf[ipos++];
    }
    return v;
}

int main() {
    n = readInt();
    posv[1] = 0;
    for (int i = 1; i <= n; ++i) {
        wgt[i] = (ll)readInt();
        ll d = (ll)readInt();
        posv[i + 1] = posv[i] + d;
    }
    const ll foot = posv[n + 1];
    for (int i = 1; i <= n; ++i) {
        prefW[i] = prefW[i - 1] + wgt[i];
        prefWP[i] = prefWP[i - 1] + wgt[i] * posv[i];
    }
    bottomCost[n + 1] = 0;
    for (int i = n; i >= 1; --i) {
        bottomCost[i] = bottomCost[i + 1] + wgt[i] * (foot - posv[i]);
    }
    // Sweep b from 2 to n; before querying b, insert the line of a = b-1.
    hull.reset();
    bool has = false;
    ll ans = 0;
    for (int b = 2; b <= n; ++b) {
        int a = b - 1;
        hull.add(-(lll)prefW[a], (lll)posv[a] * prefW[a]);
        lll best = hull.query((lll)posv[b]);
        lll cur = (lll)posv[b] * prefW[b] - (lll)prefWP[b] + best +
                  (lll)bottomCost[b + 1];
        ll cand = (ll)cur;
        if (!has || cand < ans) {
            ans = cand;
            has = true;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
