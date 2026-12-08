// UOJ #704 马超战潼关  -- naive exact version
// Model: each 0->x->y->(2n+1) path uses one bipartite edge (u,v) of the extra graph.
// A set of ambushed edges must hit every path = s-t edge cut.
// Every min cut has the form:  A subset of L (source-side L-verts),
//   cost = (n-|A|) + min_T [ (n-|T|) + e(A,T) ]   with T = R-verts NOT source-side
//        = (n-|A|) + sum_v min(1, c_v(A))
//        = n - |A| + |N(A)|
// and the number of ways to finish for a given A is 2^#{v : c_v(A)=1}
// (c_v=1 <=> either cut the single internal edge or the sink edge).
// Answer = sum over argmin A of 2^{k(A)}   (fits in __int128: <= 2^92)
#include <cstdio>
#include <cstring>
#include <cstdlib>

typedef unsigned __int128 u128;

static int n, m;
static int adjV[64][64];   // distinct neighbours
static int adjM[64][64];   // multiplicity
static int deg[64];
static int cnt[64];

static void print128(u128 x) {
    char buf[64]; int p = 0;
    if (!x) { putchar('0'); return; }
    while (x) { buf[p++] = char('0' + (int)(x % 10)); x /= 10; }
    while (p) putchar(buf[--p]);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    static int mm[64][64];
    memset(mm, 0, sizeof mm);
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        mm[u][v]++;
    }
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (mm[u][v]) { adjV[u][deg[u]] = v; adjM[u][deg[u]] = mm[u][v]; deg[u]++; }

    if (n > 26) {                      // exponential limit of this naive version
        fprintf(stderr, "#UNSUPPORTED n>26\n");
        printf("0\n");
        return 0;
    }

    memset(cnt, 0, sizeof cnt);
    int A = 0, popA = 0, nd = 0, ko = 0;   // nd=|N(A)|, ko=#{v: c_v=1}
    int best = 1 << 29;
    u128 sum = 0;
    long long total = 1LL << n;
    for (long long it = 0; it < total; it++) {
        if (it) {
            int b = __builtin_ctzll((unsigned long long)it);
            int u = b;
            if ((A >> u) & 1) {            // remove u
                for (int j = 0; j < deg[u]; j++) {
                    int v = adjV[u][j], e = adjM[u][j];
                    int c = cnt[v], a = c - e;
                    if (a == 0) { nd--; if (c == 1) ko--; }
                    else if (a == 1) ko++;
                    cnt[v] = a;
                }
                A &= ~(1 << u); popA--;
            } else {                        // add u
                for (int j = 0; j < deg[u]; j++) {
                    int v = adjV[u][j], e = adjM[u][j];
                    int c = cnt[v], a = c + e;
                    if (c == 0) { nd++; if (a == 1) ko++; }
                    else if (c == 1) ko--;
                    cnt[v] = a;
                }
                A |= 1 << u; popA++;
            }
        }
        int cost = n - popA + nd;
        if (cost < best) { best = cost; sum = 0; }
        if (cost == best) sum += ((u128)1) << ko;
    }
    print128(sum);
    putchar('\n');
    fprintf(stderr, "#mincut=%d\n", best);
    return 0;
}
