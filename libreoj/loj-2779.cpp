#include <bits/stdc++.h>
using namespace std;

/*
  LOJ #2779  [BalticOI 2018] Paths
  Count directed simple paths with >= 2 vertices whose colours are all distinct.
  Colours are distinct and only K <= 5 exist, so a valid path has at most K <= 5
  vertices, i.e. at most 4 edges.  Count by length with per-node colour counts.

    L=1 (2 vertices) : edges whose ends have different colours (counted per direction
                       directly from the adjacency lists).
    L=2 (3 vertices) : centre u, ordered pair of neighbours with pairwise distinct colours.
    L=3 (4 vertices) : middle edge (u,v).  Walk the edge in both directions; for the
                       orientation (u,v) take a from u's side and b from v's side with
                       colours of u,v,a,b pairwise distinct; summing both orientations
                       gives exactly the two directions of every path.
    L=4 (5 vertices) : middle vertex w.  A ray is w-b-a with colour(b) != colour(w) and
                       colour(a) not in {colour(w), colour(b)}; aggregate rays by the
                       colour pair (colour(b), colour(a)) using colour counts of b, then
                       combine two rays whose colour pairs are disjoint.

  Memory: adjacency as linked lists + one colour-count table = 4 arrays over N and 2M.
*/

int main() {
    int N, M, K;
    if (scanf("%d %d %d", &N, &M, &K) != 3) return 0;
    vector<int> col(N + 1, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &col[i]);

    vector<int> head(N + 1, -1), nxt(2 * M + 1), to(2 * M + 1);
    int ec = 0;
    for (int i = 0; i < M; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }

    const int W = K;                                   // colour c stored at index c-1
    vector<int> cnt((size_t)(N + 1) * W, 0);
    vector<int> deg(N + 1, 0);
    for (int u = 1; u <= N; ++u) {
        int d = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int c = col[to[e]];
            if (c >= 1 && c <= K) cnt[(size_t)u * W + (c - 1)]++;
            ++d;
        }
        deg[u] = d;
    }
    const int *C = cnt.data();
#define CC(u, c) C[(size_t)(u) * W + ((c) - 1)]

    long long ans = 0;

    /* L = 1 */
    for (int u = 1; u <= N; ++u)
        for (int e = head[u]; e != -1; e = nxt[e])
            if (col[to[e]] != col[u]) ans++;

    /* L = 2 */
    for (int u = 1; u <= N; ++u) {
        long long T = 0, sq = 0;
        for (int c = 1; c <= K; ++c) {
            if (c == col[u]) continue;
            long long x = CC(u, c);
            T += x;
            sq += x * (x - 1);
        }
        ans += T * (T - 1) - sq;
    }

    /* L = 3 : walk every directed edge */
    for (int a = 1; a <= N; ++a) {
        int ca = col[a];
        for (int e = head[a]; e != -1; e = nxt[e]) {
            int b = to[e], cb = col[b];
            if (cb == ca) continue;
            long long A = (long long)deg[a] - CC(a, ca) - CC(a, cb);
            long long B = (long long)deg[b] - CC(b, ca) - CC(b, cb);
            long long tot = A * B;
            for (int c = 1; c <= K; ++c) {
                if (c == ca || c == cb) continue;
                tot -= (long long)CC(a, c) * CC(b, c);
            }
            ans += tot;
        }
    }

    /* L = 4 : middle vertex w, two rays with disjoint colour pairs */
    if (K >= 3) {
        const int RW = K + 1;
        vector<long long> Rbuf((size_t)RW * RW, 0);
        long long *R = Rbuf.data();
        for (int w = 1; w <= N; ++w) {
            int cw = col[w];
            for (int i = 0; i < RW; ++i)
                for (int j = 0; j < RW; ++j) R[i * RW + j] = 0;
            bool any = false;
            for (int e = head[w]; e != -1; e = nxt[e]) {
                int b = to[e], cb = col[b];
                if (cb == cw) continue;
                for (int ca = 1; ca <= K; ++ca) {
                    if (ca == cw || ca == cb) continue;
                    long long add = CC(b, ca);
                    if (add) { R[cb * RW + ca] += add; any = true; }
                }
            }
            if (!any) continue;
            for (int cb = 1; cb <= K; ++cb) {
                if (cb == cw) continue;
                for (int ca = 1; ca <= K; ++ca) {
                    if (ca == cw || ca == cb) continue;
                    long long x = R[cb * RW + ca];
                    if (!x) continue;
                    for (int cc = 1; cc <= K; ++cc) {
                        if (cc == cw || cc == cb || cc == ca) continue;
                        for (int cd = 1; cd <= K; ++cd) {
                            if (cd == cw || cd == cc || cd == cb || cd == ca) continue;
                            long long y = R[cc * RW + cd];
                            if (y) ans += x * y;
                        }
                    }
                }
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
