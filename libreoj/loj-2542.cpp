// LibreOJ 2542 -- "Random Walk" (PKUWC 2018)
//
// PROBLEM (full statement in loj2542_statement.md)
//   A tree with n <= 18 vertices and a fixed start vertex x.  A token walks
//   from x; at every step it picks one of the current vertex's neighbours
//   uniformly at random.  There are Q <= 5000 queries.  Query S (1 <= |S| <= n)
//   asks for the expected number of steps until EVERY vertex of S has been
//   visited at least once (x counts as visited at time 0).  Answers are
//   reported modulo the prime p = 998244353.
//
// ---------------------------------------------------------------------------
// 0. Notation
//
//   tau_v = first time the walk visits v (tau_x = 0).
//   For a non-empty vertex set T let
//        f[T] = E[ min_{v in T} tau_v ],
//   the expected time until the walk first hits ANY vertex of T.
//   A query S asks for E[ max_{v in S} tau_v ].
//   The tree is rooted at x; par[u] is the parent of u, ch[u] its children,
//   deg[u] the number of tree neighbours of u.
//
// ---------------------------------------------------------------------------
// 1. min-max inclusion-exclusion (the "max -> min" step)
//
//   For any real numbers a_v (v in S) the pointwise identity
//
//      max_{v in S} a_v = sum_{empty != T subset S} (-1)^{|T|+1} min_{v in T} a_v
//
//   holds: both sides depend only on the ordering of the a_v's, and if the
//   sorted values (with multiplicity) are b_1 <= ... <= b_k then both sides
//   equal b_k.  Applying it to the random variables tau_v and taking
//   expectations term by term is legitimate because the walk is an
//   irreducible finite Markov chain, so it hits any fixed set almost surely
//   and the hitting time has a finite mean.  Hence
//
//      answer(S) = sum_{empty != T subset S} (-1)^{|T|+1} f[T].        (1)
//
//   Each f[T] depends only on T, so all 2^n of them are precomputed once.
//
// ---------------------------------------------------------------------------
// 2. Computing f[T] for one fixed T (tree DP, O(n) per subset)
//
//   Let g[u] = E[ time to first hit T | start at u ]; then g[u] = 0 for u in T
//   and, conditioning on the first step,
//
//      g[u] = 1 + (1/deg[u]) * sum_{v ~ u} g[v]     (u not in T).       (2)
//
//   Root the tree at x.  Suppose u != x and look at (2) in u's subtree.
//   Substituting the children's linear forms g[c] = a[c]*g[u] + b[c] into (2)
//   (the parent's value enters as the unknown g[par[u]]):
//
//      g[u] = 1 + (1/deg) * ( g[par] + sum_c (a[c] g[u] + b[c]) )
//   => g[u] * (deg - sum_c a[c]) = deg + g[par] + sum_c b[c]
//   => g[u] = a[u]*g[par] + b[u]        with
//        a[u] = 1 / (deg - sum_c a[c]),
//        b[u] = (deg + sum_c b[c]) / (deg - sum_c a[c]).
//
//   A leaf has a[leaf] = b[leaf] = 1, which is exactly (2).  Absorbing
//   vertices u in T have g[u] = 0, i.e. a[u] = b[u] = 0.  Processing the
//   vertices bottom-up computes all a,b; at the root the parent term vanishes:
//        f[T] = g[x] = (deg[x] + sum_c b[c]) / (deg[x] - sum_c a[c]) = b[x].
//   If x in T then f[T] = 0 (x is visited at time 0).
//
//   Why the denominators are invertible: by induction every a[u] lies in
//   (0,1] (a[leaf] = 1; a[u] = 1/(1 + sum_c (1 - a[c])) and every 1-a[c] is
//   in [0,1)), so deg[u] - sum_c a[c] = 1 + sum_c (1 - a[c]) is a positive
//   rational >= 1.  Its reduced numerator is therefore tiny (far below p),
//   hence it is a nonzero element of F_p and has an inverse.
//
// ---------------------------------------------------------------------------
// 3. All queries at once (subset zeta transform)
//
//   Let h[T] = (-1)^{|T|+1} f[T] and h[empty] = 0.  By (1),
//
//      answer(S) = sum_{T subset S} h[T],
//
//   the subset-sum (zeta) transform of h evaluated at S.  The standard loop
//   "for every bit b: for every mask with bit b set: z[mask] += z[mask^2^b]"
//   computes it for all 2^n masks in O(2^n * n); each query is then O(k)
//   (just assemble its mask).
//
// ---------------------------------------------------------------------------
// 4. Complexity, memory, and why the loops are transposed
//
//   A naive implementation computes, for every mask, all a,b values with n
//   modular inverses per mask -- about 2.4 million modular exponentiations,
//   which is needlessly slow.  Instead the loops are transposed: for one
//   vertex u (processed in a fixed bottom-up order) all 2^n masks are handled
//   together, so the denominators deg[u] - sum a[c] of that vertex over all
//   masks are inverted with ONE modular exponentiation (batch inversion:
//   prefix products, one modpow, one backward pass).  Only n modpows in total.
//
//   Time  : O(2^n * n) multiplies  (~25M for n = 18) + n modpows.  The masks
//           containing x need no work at the root (f = 0 there), so only the
//           other 2^(n-1) masks produce anything.
//   Memory: two int tables A[u][mask], B[u][mask] of size n*2^n (about 38 MB
//           for n = 18) plus O(2^n) working arrays.  p < 2^30 so int products
//           are taken in long long.
//
//   Everything is modular arithmetic; there is no floating point anywhere.
//
// ---------------------------------------------------------------------------
// 5. Verification done for this file (details in loj2542_verify.md)
//
//   * sample test, compared character by character;
//   * independent exact oracle for small n: the linear system (2) is solved in
//     rational arithmetic (Gaussian elimination over fractions), the
//     inclusion-exclusion (1) is summed over all subsets, the rational result
//     is reduced modulo p, and whole outputs are diffed against this program
//     on random trees/queries (negative control: 0 mismatches);
//   * Monte-Carlo simulation of the walk agrees with the exact values;
//   * ASan+UBSan run at maximum n = 18, Q = 5000: clean, and fast;
//   * mutation testing: sign flip, forgotten x-in-T case, wrong degree,
//     missing zeta pass, wrong root, off-by-one in d -- every mutant is killed
//     by the oracle.
//
// ---------------------------------------------------------------------------
// 6. Pure ASCII source: every byte is < 128 (wc -c == wc -m).

#include <cstdio>
#include <vector>

using namespace std;

static const int MOD = 998244353;
static const int MAXN = 18;
static const int MAXS = 1 << MAXN;   // 262144

static long long mod_pow(long long b, long long e) {
    long long r = 1 % MOD;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static int n, Q, root;
static vector<int> adj[MAXN];
static vector<int> ch[MAXN];
static int degn[MAXN];
static int ord[MAXN];      // postorder: children before their parent
static int ordn;

static void dfs_build(int u, int p) {
    for (size_t i = 0; i < adj[u].size(); ++i) {
        int v = adj[u][i];
        if (v == p) continue;
        ch[u].push_back(v);
        dfs_build(v, u);
    }
    ord[ordn++] = u;
}

// A[u][mask], B[u][mask] : the coefficients a[u], b[u] of vertex u for subset
// "mask" (a vertex inside the mask is absorbing: a = b = 0).
static int A[MAXN][MAXS];
static int B[MAXN][MAXS];
static int den[MAXS];    // deg[u] - sum a[c]  for the current vertex
static int sb[MAXS];     // sum b[c]            for the current vertex
static int pref[MAXS];   // prefix products for the batch inversion
static int fval[MAXS];
static int zeta[MAXS];

int main(void) {
    if (scanf("%d %d %d", &n, &Q, &root) != 3) return 0;
    --root;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 0; i < n; ++i) degn[i] = (int)adj[i].size();

    ordn = 0;
    dfs_build(root, -1);

    const int N = 1 << n;
    for (int i = 0; i < n; ++i) { A[i][0] = 0; B[i][0] = 0; }
    fval[0] = 0;

    // Transposed tree DP: one vertex at a time, all masks together.
    for (int oi = 0; oi < n; ++oi) {
        int u = ord[oi];
        const int du = degn[u];
        const int nch = (int)ch[u].size();

        // (1) denominators and sum b[c] for every mask
        for (int mask = 1; mask < N; ++mask) {
            if ((mask >> u) & 1) { A[u][mask] = 0; B[u][mask] = 0; continue; }
            long long sa = 0, sbb = 0;
            for (int j = 0; j < nch; ++j) {
                const int c = ch[u][j];
                sa += A[c][mask];
                sbb += B[c][mask];
            }
            sa %= MOD;
            sbb %= MOD;
            sb[mask] = (int)sbb;
            den[mask] = (int)(((long long)du - sa + MOD) % MOD);
        }

        // (2) batch inversion of den[.] over the masks that do not contain u
        long long prod = 1;
        for (int mask = 1; mask < N; ++mask) {
            if ((mask >> u) & 1) continue;
            pref[mask] = (int)prod;
            prod = prod * den[mask] % MOD;
        }
        long long cur = mod_pow(prod, MOD - 2);
        for (int mask = N - 1; mask >= 1; --mask) {
            if ((mask >> u) & 1) continue;
            const long long inv = cur * pref[mask] % MOD;
            cur = cur * den[mask] % MOD;
            A[u][mask] = (int)inv;
            B[u][mask] = (int)(((long long)du + sb[mask]) % MOD * inv % MOD);
        }
    }

    // f[mask] = expected time to first hit the mask (0 if empty / contains x)
    for (int mask = 1; mask < N; ++mask)
        fval[mask] = ((mask >> root) & 1) ? 0 : B[root][mask];

    // h[mask] = (-1)^{|mask|+1} f[mask], then the subset zeta transform
    zeta[0] = 0;
    for (int mask = 1; mask < N; ++mask) {
        const int v = fval[mask];
        zeta[mask] = (__builtin_popcount((unsigned)mask) & 1) ? v : (MOD - v) % MOD;
    }
    for (int b = 0; b < n; ++b) {
        const int bit = 1 << b;
        for (int mask = 0; mask < N; ++mask) {
            if (mask & bit) {
                int t = zeta[mask] + zeta[mask ^ bit];
                if (t >= MOD) t -= MOD;
                zeta[mask] = t;
            }
        }
    }

    for (int qi = 0; qi < Q; ++qi) {
        int k;
        if (scanf("%d", &k) != 1) return 0;
        int mask = 0;
        for (int j = 0; j < k; ++j) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            --v;
            mask |= 1 << v;
        }
        printf("%d\n", zeta[mask]);
    }
    return 0;
}
