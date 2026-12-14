// Hydro /p/luogu-P10264  [GESP202403 Level 8] "Connecting Bamboo Poles"
//
// Process: cards A[l..r] are appended to the back of a queue one by one.
// Before appending value x, if x already sits in the queue, delete the old x,
// every card behind it, and the new card itself. Otherwise append x.
// For every query [l, r] print how many cards remain.
//
// Key facts used below
// --------------------
// (F1) The queue behaves as a stack and always holds pairwise DISTINCT values:
//      a duplicate is consumed on arrival, and a deletion always cuts a suffix.
//      So the final answer is at most 13 (the values are in [1, 13]).
// (F2) Let nxt[p] be the next position > p with A[nxt[p]] == A[p] (INF if none).
//      A card can only be deleted by a card of its own value, so p lives until
//      nxt[p]. At that moment A[p] is the only card with that value in the
//      stack, cutting there empties the whole suffix from p on. Hence the
//      segment [p, nxt[p]] ends with an EMPTY stack, and nxt[p] is the FIRST
//      such moment (nothing before it can delete p). This is the whole trick:
//      nxt[] is just the "next equal value" array, no simulation is needed.
// (F3) Query greedy: p = l, ans = 0.
//        if nxt[p] <= r: the block [p, nxt[p]] vanishes, p = nxt[p] + 1;
//        else:          p is never deleted inside the query, ans++, p = p + 1.
//      Validity: a surviving position q has no equal value after it inside the
//      query, so no vanished block contains the value of an already surviving
//      card. A block therefore never "sees" the cards kept below it and its
//      emptiness does not depend on them.
// (F4) By (F1) at most 13 positions survive, so the loop above performs at
//      most 13 counted steps. The chain of vanishing blocks between two
//      survivors is accelerated by binary lifting on h[p] = nxt[p] + 1
//      (h[p] > p, so the graph is a DAG), skipping while the landing point
//      stays <= r + 1.
//
// Complexity: O((n + q) log n) time, O(n log n) memory per test case.

#include <cstdio>
#include <vector>

using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

        // nxt[i] = next position with the same value, n + 1 when absent.
        vector<int> nxt(n + 2, n + 1);
        int last[14];
        for (int v = 1; v <= 13; v++) last[v] = n + 1;
        for (int i = n; i >= 1; i--) {
            nxt[i] = last[a[i]];
            last[a[i]] = i;
        }

        // h[p] = position just after the block [p, nxt[p]];
        // BIG = n + 2 is larger than every possible r + 1, so a dangling
        // chain can never be used.
        const int BIG = n + 2;
        vector<int> h(n + 3);
        for (int p = 1; p <= n; p++) h[p] = nxt[p] + 1;  // in [p + 2, n + 2]
        h[n + 1] = BIG;
        h[BIG] = BIG;

        int LOG = 1;
        while ((1 << LOG) <= n + 2) LOG++;
        vector<vector<int> > up(LOG, vector<int>(n + 3, BIG));
        for (int p = 1; p <= BIG; p++) up[0][p] = h[p];
        for (int k = 1; k < LOG; k++)
            for (int p = 1; p <= BIG; p++) up[k][p] = up[k - 1][up[k - 1][p]];

        int q;
        scanf("%d", &q);
        while (q--) {
            int l, r;
            scanf("%d%d", &l, &r);
            int p = l, ans = 0;
            while (p <= r) {
                for (int k = LOG - 1; k >= 0; k--)
                    if (up[k][p] <= r + 1) p = up[k][p];
                if (p > r) break;
                ans++;  // p survives: no equal value after it inside [l, r]
                p++;
            }
            printf("%d\n", ans);
        }
    }
    return 0;
}
