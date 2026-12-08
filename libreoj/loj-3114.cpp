// LOJ #3114 "SDOI2019" Moving Coins
// displayId = API id = 3114, checker = lines, 2 subtasks, 1000 ms / 256 MiB.
//
// Problem.  A 1 x n board holds m coins in distinct cells.  A move takes one
// coin and slides it left by at least one cell, without leaving the board and
// without passing another coin.  Alice moves first; a player unable to move
// loses (that is exactly the position 1,2,...,m).  Count the initial m-subsets
// of cells on which Alice wins.  Answer modulo 1e9+9.
//
// Reduction (Silver Dollar game).  Write the occupied cells as
//   x_1 < x_2 < ... < x_m,  and set x_0 = 0.
// Put g_i = x_i - x_{i-1} - 1 >= 0 (gaps) and r = n - x_m >= 0 (cells right of
// the last coin).  Then (g_1,...,g_m,r) is a bijection onto all m-subsets,
// subject to  sum g_i + r = n - m.
//
// Claim: the position is a P-position (previous player wins, i.e. Alice loses)
// iff  XOR  of  h_i = g_i  over  i = m, m-2, m-4, ...  equals zero.
//
// Proof of the claim.  Pair the coins from the right:
//   m even: pairs (1,2),(3,4),...,(m-1,m);
//   m odd : pairs (0,1),(2,3),...,(m-2,m-1) with a virtual coin 0 fixed at 0.
// The right coin of every pair is the one with index i == m (mod 2); its heap
// is h = x_i - x_{i-1} - 1, i.e. the distance the right coin may still shrink.
//  (a) Moving a right coin left by d turns its heap h into any h' in [0,h),
//      so every Nim move is legal.  (b) Moving a left coin (i != m mod 2) left
//      by d enlarges the heap of its own pair by exactly d.  The opponent can
//      undo it by moving the right coin of that pair left by d, which is legal
//      because after the first move that right coin still has at least h+1+d
//      cells to its left.  Hence every move that is not a Nim move is
//      answerable by re-establishing the previous heap vector, and the game is
//      exactly Nim on the heaps h (normal play, last move wins).  So a position
//      is losing iff all heaps XOR to 0.                              []
//
// Counting the losing positions.  Let k = ceil(m/2) be the number of heaps and
// S = n - m.  Let  f[t] = number of k-tuples (h_1,...,h_k) of non-negative
// integers with XOR zero and sum t.  For a fixed tuple of sum t the remaining
// m-k gaps and the tail r are free non-negative variables with total S - t
// (there are m-k+1 of them), giving C(S-t+m-k, m-k) completions.  Therefore
//   #losing = sum_{t=0..S} f[t] * C(S-t+m-k, m-k),
//   #winning = C(n,m) - #losing.
//
// To compute f[t]: a k-tuple is described bit by bit; at bit b let c_b be the
// number of heaps whose bit b is set.  XOR zero means every c_b is even, and
// the number of ways to choose which heaps is C(k,c_b).  The sum equals
// sum_b c_b * 2^b, so f is the coefficient list of the product over b of
//   sum_{c even, 0<=c<=k} C(k,c) * z^(c*2^b),
// which is a knapsack over the O(log S) bits.  Each bit is applied in place,
// scanning t downwards: every update writes to a strictly larger index, so no
// term is used twice.
//
// Complexity: O(S * k * log S) time (S = n-m <= 150000, k <= 25, log S <= 18),
// O(S) memory.  n < 1e9+9, so all binomials are computed with factorials and
// one modular inverse, and 1e9+9 is prime (no inverse of a non-invertible
// element is ever taken).

#include <cstdio>
#include <cstring>

typedef long long ll;
static const int MOD = 1000000009;
static const int MAXN = 150005;

static int fact[MAXN], invfact[MAXN], f[MAXN], coef[MAXN];

// Modular exponentiation; exponent fits in int but ll is used for safety.
static int pw(int a, int e) {
    ll r = 1, b = a % MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// C(n,k) mod MOD, 0 <= n <= 150000.
static int C(int n, int k) {
    if (k < 0 || n < 0 || k > n) return 0;
    return (int)((ll)fact[n] * invfact[k] % MOD * invfact[n - k] % MOD);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    // The statement guarantees 1 <= m <= n; keep the guard anyway.
    if (m <= 0 || m > n) { printf("0\n"); return 0; }

    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[n] = pw(fact[n], MOD - 2);
    for (int i = n; i > 0; --i) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    const int S = n - m;
    const int k = (m + 1) / 2;   // number of Nim heaps
    const int extra = m - k;     // free variables besides the heaps: m-k+1 total

    // coef[c] = C(k,c) for even c.
    for (int c = 0; c <= k; c += 2) coef[c] = C(k, c);

    memset(f, 0, sizeof(int) * (S + 1));
    f[0] = 1;
    long long w = 1;
    while (w <= S) {
        // Only sums up to k*(w-1) are reachable using bits below w.
        long long limll = (long long)k * (w - 1);
        int lim = (limll > S) ? S : (int)limll;
        for (int t = lim; t >= 0; --t) {
            int v = f[t];
            if (v == 0) continue;
            for (int c = 2; c <= k; c += 2) {
                long long nt = (long long)t + (long long)c * w;
                if (nt > S) break;
                int &dst = f[(int)nt];
                dst = (int)((dst + (ll)v * coef[c]) % MOD);
            }
        }
        w <<= 1;
    }

    ll lose = 0;
    for (int t = 0; t <= S; ++t) {
        if (f[t] == 0) continue;
        lose += (ll)f[t] * C(S - t + extra, extra) % MOD;
        if (lose >= (ll)MOD * 4) lose %= MOD;
    }
    lose %= MOD;

    int total = C(n, m);
    int ans = (int)((total - lose) % MOD);
    if (ans < 0) ans += MOD;
    printf("%d\n", ans);
    return 0;
}
