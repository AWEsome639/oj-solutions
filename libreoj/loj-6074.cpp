// LOJ 6074 / "2017 Shandong Round 1 Training Day6" Subsequence
//
// Problem.  Given a string s over the first 9 lowercase letters, answer q queries
//   (l, r): how many *distinct* subsequences does s[l..r] have (mod 1e9+7)?
//   n, q <= 1e5.
//
// ---------------------------------------------------------------------------
// Derivation (kept in the source on purpose).
//
// Let T    = number of distinct subsequences of the processed prefix, the EMPTY
//            subsequence included;
//     d[c] = number of distinct NON-empty subsequences of that prefix whose last
//            character is c.
// Every non-empty distinct subsequence has exactly one last character, hence
//
//     T = 1 + sum_c d[c].                                              (1)
//
// Append the character x.  The set of distinct subsequences becomes
//   {u : u in old set}  union  {u + x : u in old set},
// so the subsequences ending in x are exactly the old *T* strings u + x (they are
// pairwise distinct because u is), i.e.  d[x]' = T;  for c != x no new string
// ends in c, so d[c]' = d[c].  The overlap between the old set and the new
// strings ending in x has size d[x] (an old subsequence ending in x is u + x for
// u = its prefix).  Therefore
//
//     T' = T + T - d[x] = 2T - d[x],      d[x]' = T,     d[c]' = d[c] (c != x).
//
// This is a LINEAR map on the row vector v = (T, d[0], ..., d[ALPHA-1]):
// v' = v * M_x, where M_x is the identity except for
//     M_x[0][0] = 2,  M_x[1+x][0] = -1,  M_x[0][1+x] = 1,
// i.e.  column 0 of M_x is 2*e_0 - e_{1+x}  and  column 1+x is e_0.
// Its inverse N_x = M_x^{-1} (from T = d[x]', d[x] = 2 d[x]' - T'):
//     row 0 of N_x = -e_{1+x},   row 1+x of N_x = e_0 + 2 e_{1+x},
//     all other rows = e_j.
//
// A query [l, r] applies M_{s_l} M_{s_{l+1}} ... M_{s_r} to the initial vector
// e_0^T (T = 1, all d = 0); the answer is the resulting T minus 1 (the problem
// does not count the empty subsequence).
//
// Let P[i] = M_{s_1} M_{s_2} ... M_{s_i} (P[0] = I).  The range product is
//     P[l-1]^{-1} P[r],
// and   e_0^T P[l-1]^{-1} P[r] e_0 = (row 0 of P[l-1]^{-1}) . (col 0 of P[r]).
// Maintain P and Q = P^{-1} while scanning:
//     P[i] = P[i-1] M_x  =>  col 0      <- 2*col 0 - col (1+x),
//                            col (1+x)  <- old col 0,  all other cols unchanged;
//     Q[i] = N_x Q[i-1]  =>  row 0      <- -row (1+x),
//                            row (1+x)  <- row 0 + 2*row (1+x),
//                            all other rows unchanged.
// Both updates touch O(1) rows/columns of a DIM x DIM matrix, i.e. O(DIM)
// numbers per character.  Storing col 0 of P[i] and row 0 of Q[i] for every i
// lets each query be answered by one dot product of length DIM.
//
// Complexity: O(DIM * (n + q)) time, O(DIM * n) memory.
// All arithmetic is modulo 1e9+7 and no division is used.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>

namespace {

const int MOD = 1000000007;
const int ALPHA = 26;          // statement guarantees letters a..i only
const int DIM = ALPHA + 1;     // state = (T, d[0..ALPHA-1])

char *ibuf;
int ipos, ilen;

inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ipos++;
    }
    return x;
}

} // namespace

int main() {
    const size_t CAP = 1u << 22;   // 4 MiB; n, q <= 1e5 so this is plenty
    ibuf = (char *)malloc(CAP);
    if (!ibuf) return 1;
    ilen = (int)fread(ibuf, 1, CAP, stdin);
    ipos = 0;

    // The first token is the string.  Count it first and size every array
    // exactly (no fixed cap, so no silent truncation of any input).
    int spos = 0;
    while (spos < ilen && (ibuf[spos] < 'a' || ibuf[spos] > 'z')) spos++;
    int n = 0;
    while (spos + n < ilen && ibuf[spos + n] >= 'a' && ibuf[spos + n] <= 'z') n++;
    ipos = spos + n;

    int *str = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *colT = (int *)malloc(sizeof(int) * (size_t)(n + 1) * DIM);
    int *rowT = (int *)malloc(sizeof(int) * (size_t)(n + 1) * DIM);
    if (!str || !colT || !rowT) return 1;
    for (int i = 0; i < n; i++) str[i] = ibuf[spos + i] - 'a';

    // ---- maintain P (prefix product) and Q (its inverse), row-major ----
    static int P[DIM][DIM], Q[DIM][DIM];
    for (int i = 0; i < DIM; i++)
        for (int j = 0; j < DIM; j++)
            P[i][j] = Q[i][j] = (i == j) ? 1 : 0;

    for (int k = 0; k < DIM; k++) {
        colT[k] = P[k][0];        // index 0: column 0 of identity
        rowT[k] = Q[0][k];        // index 0: row 0 of identity
    }

    int oldCol0[DIM], oldRow0[DIM], oldRowX[DIM];
    for (int i = 1; i <= n; i++) {
        int x = str[i - 1];
        int cx = 1 + x;           // state index of d[x]

        // ----- P <- P * M_x -----
        for (int k = 0; k < DIM; k++) oldCol0[k] = P[k][0];
        for (int k = 0; k < DIM; k++) {
            long long v = 2LL * oldCol0[k] - P[k][cx];
            v %= MOD;
            if (v < 0) v += MOD;
            P[k][0] = (int)v;
        }
        for (int k = 0; k < DIM; k++) P[k][cx] = oldCol0[k];

        // ----- Q <- N_x * Q -----
        for (int k = 0; k < DIM; k++) {
            oldRow0[k] = Q[0][k];
            oldRowX[k] = Q[cx][k];
        }
        for (int k = 0; k < DIM; k++) {
            Q[0][k] = oldRowX[k] ? MOD - oldRowX[k] : 0;         // -row (1+x)
            long long v = (long long)oldRow0[k] + 2LL * oldRowX[k];
            Q[cx][k] = (int)(v % MOD);                           // row 0 + 2*row (1+x)
        }

        int *pc = colT + (size_t)i * DIM;
        int *pq = rowT + (size_t)i * DIM;
        for (int k = 0; k < DIM; k++) {
            pc[k] = P[k][0];
            pq[k] = Q[0][k];
        }
    }

    // ---- answer queries ----
    int q = readInt();
    static char obuf[1 << 16];
    int olen = 0;
    char tmp[16];
    for (int qi = 0; qi < q; qi++) {
        int l = readInt();
        int r = readInt();
        const int *row = rowT + (size_t)(l - 1) * DIM;
        const int *col = colT + (size_t)r * DIM;
        long long acc = 0;
        for (int k = 0; k < DIM; k++) {
            acc += (long long)row[k] * col[k] % MOD;
            if (acc >= (long long)MOD * MOD) acc %= MOD;
        }
        acc %= MOD;
        long long ans = acc - 1;
        if (ans < 0) ans += MOD;

        int t = 0;
        if (ans == 0) tmp[t++] = '0';
        while (ans > 0) { tmp[t++] = (char)('0' + ans % 10); ans /= 10; }
        if (olen + t + 2 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        while (t > 0) obuf[olen++] = tmp[--t];
        obuf[olen++] = '\n';
    }
    if (olen > 0) fwrite(obuf, 1, olen, stdout);
    return 0;
}
