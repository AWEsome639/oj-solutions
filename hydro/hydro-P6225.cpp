// Hydro /p/luogu-P6225  [eJOI 2019] Xoranges
//
// Task.  Array a[1..n] of non-negative integers, q operations:
//   1 i j : set a[i] = j
//   2 u l : with lo = min(u,l), hi = max(u,l), print the XOR of the XOR-sums
//           of all subintervals [x,y] of [lo,hi].
//           (The statement names the two bounds "u l"; min/max makes the
//            answer independent of that order, so both readings agree.)
//
// Derivation.
// 1) The requested value XORs the XOR-sum of every subinterval of [lo,hi].
//    An element a[i] appears in exactly m[i] of those subintervals, where
//        m[i] = (i-lo+1) * (hi-i+1)
//    (pick the left end anywhere in [lo,i], the right end anywhere in [i,hi]).
//    XOR-ing one value an even number of times cancels it, therefore
//        answer = XOR of a[i] over i in [lo,hi] with m[i] odd.
// 2) m[i] is odd  <=>  both factors odd
//                <=>  (i-lo) even and (hi-i) even
//                <=>  i = lo (mod 2) and i = hi (mod 2).
//    So if lo and hi have different parity, the answer is 0; otherwise it is
//    the XOR of a[i] for i in [lo,hi] whose parity equals lo's parity.
// 3) Keep two Fenwick trees over prefix XOR (odd slots and even slots).
//    Assigning a[i] = j changes every prefix XOR that covers i by the same
//    delta = old_value xor j, i.e. it is one point XOR-update.  A range XOR is
//    the XOR of two prefix XORs.  O(log n) per operation, O(n) memory.
//
// Everything below is iterative; input/output use scanf/printf only.

#include <cstdio>
#include <algorithm>

static const int MAXN = 200000 + 5;

int n, q;
int a[MAXN];
int bit[2][MAXN];

static inline void upd(int p, int i, int v) {
    for (; i <= n; i += i & -i) bit[p][i] ^= v;
}

static inline int pref(int p, int i) {
    int r = 0;
    for (; i > 0; i -= i & -i) r ^= bit[p][i];
    return r;
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        upd(i & 1, i, a[i]);
    }
    while (q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int i, j;
            scanf("%d %d", &i, &j);
            int delta = a[i] ^ j;
            a[i] = j;
            upd(i & 1, i, delta);
        } else {
            int u, l;
            scanf("%d %d", &u, &l);
            int lo = std::min(u, l), hi = std::max(u, l);
            if ((lo & 1) != (hi & 1)) {
                printf("0\n");
            } else {
                int p = lo & 1;
                printf("%d\n", pref(p, hi) ^ pref(p, lo - 1));
            }
        }
    }
    return 0;
}
