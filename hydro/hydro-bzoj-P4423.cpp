// BZOJ P4423 [AMPPZ2013] Bytehattan
// n*n lattice points, delete one grid edge per query (forced online),
// answer whether the two endpoints are still connected.
//
// Key fact (plane graph): an edge e is a bridge in its component iff the
// same face lies on both sides of e.  Deleting a non-bridge edge merges the
// two faces on its sides; deleting a bridge merges nothing.
// So: DSU over the (n-1)*(n-1) unit squares plus the outer face.
//   find(face left of e) == find(face right of e)  =>  e is a bridge
//                                                   =>  answer NIE
//   otherwise                                    =>  answer TAK and union.
#include <cstdio>

static const int MAXF = 1500 * 1500 + 5;
static int par[MAXF], sz[MAXF];

static int find(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static char obuf[1 << 20];
static int olen = 0;

static inline void emit(const char *s) {
    if (olen + 4 > (1 << 20)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    obuf[olen] = s[0];
    obuf[olen + 1] = s[1];
    obuf[olen + 2] = s[2];
    obuf[olen + 3] = s[3];
    olen += 4;
}

int main() {
    int n, k;
    if (scanf("%d%d", &n, &k) != 2) return 0;
    const int M = n - 1;            // squares per side
    const int OUT = M * M + 1;      // outer face id
    const int tot = M * M + 1;
    for (int i = 1; i <= tot; ++i) { par[i] = i; sz[i] = 1; }

    int prevTak = 1;                // first query uses the first triple
    for (int qi = 0; qi < k; ++qi) {
        int a1, b1, a2, b2;
        char c1, c2;
        if (scanf("%d%d %c%d%d %c", &a1, &b1, &c1, &a2, &b2, &c2) != 6) break;
        int a, b;
        char c;
        if (prevTak) { a = a1; b = b1; c = c1; }
        else         { a = a2; b = b2; c = c2; }

        int f1, f2;
        if (c == 'N') {             // edge (a,b)-(a,b+1)
            f1 = (a >= 2 && b <= M) ? (a - 2) * M + b : OUT;
            f2 = (a <= M && b <= M) ? (a - 1) * M + b : OUT;
        } else {                    // edge (a,b)-(a+1,b)
            f1 = (b >= 2 && a <= M) ? (a - 1) * M + (b - 1) : OUT;
            f2 = (b <= M && a <= M) ? (a - 1) * M + b : OUT;
        }

        int r1 = find(f1), r2 = find(f2);
        if (r1 == r2) {
            emit("NIE\n");
            prevTak = 0;
        } else {
            if (sz[r1] < sz[r2]) { int t = r1; r1 = r2; r2 = t; }
            par[r2] = r1;
            sz[r1] += sz[r2];
            emit("TAK\n");
            prevTak = 1;
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
