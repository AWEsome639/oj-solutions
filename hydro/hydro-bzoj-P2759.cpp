// BZOJ P2759 "A good dynamic tree problem" (Hydro bzoj-P2759)
// ---------------------------------------------------------------------------
// n unknowns x[1..n] with n congruences  x[i] = k[i]*x[p[i]] + b[i]  (mod 10007).
// Operations:
//   A a        -> print x[a] : -1 if unsolvable, -2 if x[a] is not unique,
//                 otherwise the residue.
//   C a x y z  -> set k[a]=x, p[a]=y, b[a]=z.
//
// Model: every node has out-degree one, so every component of the graph is a
// unicyclic component (one cycle with trees hanging on it).  A Link-Cut Tree
// stores all edges i -> p[i] of a component except one cycle edge.  That
// detached edge is kept in ext[] at the LCT root of the component, therefore
// every LCT tree is a plain rooted tree whose root is a cycle node and whose
// ext[] target lies inside the same tree.
//
// Node i owns the affine map f_i(x) = k[i]*x + b[i] (mod 10007).  For a path
// v1 (shallowest) ... vt (deepest) the splay aggregate R stores
//     R = f_vt o f_v(t-1) o ... o f_v1 ,
// so applying R to x[parent(v1)] yields x[vt].  Only R is needed: for a subtree
// (L, i, R) the aggregate is R_R o f_i o R_L.
//
// Query on a: let r be the LCT root of a's tree.  Splaying the leftmost node
// leaves the path without r in its right subtree, hence
//     x[a] = K1*x[r] + B1  and  x[c] = K2*x[r] + B2 ,  c = ext[r] .
// Substituting x[r] = k[r]*x[c] + b[r] gives one linear congruence in x[r]:
//     (1 - k[r]*K2) * x[r] = k[r]*B2 + b[r]   (mod 10007).
// 10007 is prime, so the coefficient is invertible iff it is non-zero.
//
// Everything is iterative (no recursion): access, splay and the root search are
// loops, so a 3*10^4 deep chain cannot overflow the stack.
// ---------------------------------------------------------------------------

#include <cstdio>

static const int MOD = 10007;
static const int MAXN = 30012;

static int ch[MAXN][2];
static int fa[MAXN];
static int kk[MAXN];   // k[i]
static int bb[MAXN];   // b[i]
static int pp[MAXN];   // p[i] (only used while building the forest)
static int ext[MAXN];  // detached edge of an LCT root (target inside its tree)
static int Rk[MAXN];   // aggregate: k of R
static int Rb[MAXN];   // aggregate: b of R
static int invv[MOD];  // modular inverses of 1..MOD-1

static inline void upd(int x) {
    int l = ch[x][0], r = ch[x][1];
    int kl = 1, bl = 0, kr = 1, br = 0;
    if (l) { kl = Rk[l]; bl = Rb[l]; }
    if (r) { kr = Rk[r]; br = Rb[r]; }
    // tmp = f_x o R_L
    int tk = kk[x] * kl % MOD;
    int tb = (kk[x] * bl + bb[x]) % MOD;
    // R = R_R o tmp
    Rk[x] = kr * tk % MOD;
    Rb[x] = (kr * tb + br) % MOD;
}

static inline bool isRoot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}

static void rotate(int x) {
    int y = fa[x], z = fa[y];
    int d = (ch[y][1] == x) ? 1 : 0;
    int b = ch[x][d ^ 1];
    if (!isRoot(y)) ch[z][ch[z][1] == y ? 1 : 0] = x;
    fa[x] = z;
    ch[x][d ^ 1] = y;
    fa[y] = x;
    ch[y][d] = b;
    if (b) fa[b] = y;
    upd(y);
    upd(x);
}

static void splay(int x) {
    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y)) {
            bool zigzig = ((ch[y][1] == x) == (ch[z][1] == y));
            if (zigzig) rotate(y); else rotate(x);
        }
        rotate(x);
    }
}

static void access(int x) {
    int y = 0, t = x;
    while (t) {
        splay(t);
        ch[t][1] = y;
        upd(t);
        y = t;
        t = fa[t];
    }
    splay(x);
}

// root of the LCT tree containing x; the root ends up splayed
static int findRoot(int x) {
    access(x);
    while (ch[x][0]) x = ch[x][0];
    splay(x);
    return x;
}

// x must be the root of its own LCT tree
static void linkRoot(int x, int y) {
    access(x);
    fa[x] = y;
}

int main() {
    invv[1] = 1;
    for (int i = 2; i < MOD; i++)
        invv[i] = (int)((long long)(MOD - MOD / i) * invv[MOD % i] % MOD);

    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        int k, p, b;
        if (scanf("%d %d %d", &k, &p, &b) != 3) return 0;
        kk[i] = k % MOD;
        bb[i] = b % MOD;
        pp[i] = p;
        ch[i][0] = ch[i][1] = 0;
        fa[i] = 0;
        ext[i] = 0;
        Rk[i] = kk[i];
        Rb[i] = bb[i];
    }

    // Building phase, i in increasing order.  Node i has no parent yet (only
    // its own outgoing edge has not been added), so it is a tree root and each
    // edge is either linked, or - if it would close a cycle - kept in ext[i].
    for (int i = 1; i <= n; i++) {
        int y = pp[i];
        if (findRoot(y) == i) ext[i] = y;
        else linkRoot(i, y);
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;
    char op[4];
    while (q--) {
        if (scanf("%1s", op) != 1) break;
        if (op[0] == 'A') {
            int a;
            if (scanf("%d", &a) != 1) break;
            int r = findRoot(a);           // r splayed; (r,a] is its right subtree
            int K1 = 1, B1 = 0;
            if (ch[r][1]) { K1 = Rk[ch[r][1]]; B1 = Rb[ch[r][1]]; }
            int c = ext[r];
            int K2 = 1, B2 = 0;
            if (c != r) {
                access(c);
                int r2 = c;
                while (ch[r2][0]) r2 = ch[r2][0];
                splay(r2);
                if (ch[r2][1]) { K2 = Rk[ch[r2][1]]; B2 = Rb[ch[r2][1]]; }
            }
            int rhs = (int)(((long long)kk[r] * B2 + bb[r]) % MOD);
            int coef = (int)((1 - (long long)kk[r] * K2 % MOD + MOD) % MOD);
            if (coef == 0) {
                printf("%s\n", rhs == 0 ? "-2" : "-1");
            } else {
                int xr = (int)((long long)rhs * invv[coef] % MOD);
                printf("%d\n", (int)(((long long)K1 * xr + B1) % MOD));
            }
        } else {
            int a, x, y, z;
            if (scanf("%d %d %d %d", &a, &x, &y, &z) != 4) break;
            int r = findRoot(a);
            if (a == r) {
                ext[a] = 0;                // drop the detached cycle edge
            } else {
                access(a);                 // a splayed; left subtree is (r, p[a]]
                int L = ch[a][0];
                ch[a][0] = 0;
                if (L) fa[L] = 0;
                upd(a);
                ext[a] = 0;                // a is a root without an outgoing edge
                int c = ext[r];
                if (c) {
                    int rc = findRoot(c);
                    if (rc == a) {
                        // the dropped edge was a cycle edge, so r's real edge is
                        // needed as a tree edge; otherwise the component would be
                        // split in the LCT while still connected in the graph
                        linkRoot(r, c);
                        ext[r] = 0;
                    }
                }
            }
            splay(a);
            kk[a] = x % MOD;
            bb[a] = z % MOD;
            upd(a);
            int ra = findRoot(a);          // always a root at this point
            int rn = findRoot(y);
            if (rn == ra) {
                ext[ra] = y;               // the new edge closes a cycle
            } else {
                linkRoot(ra, y);
                ext[ra] = 0;
            }
        }
    }
    return 0;
}
