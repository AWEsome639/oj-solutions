// LOJ 2731 "JOISC 2016 Day 1" board game (Solitaire, JOI spring camp 2016 day1 T3)
//
// Board: 3 rows x N columns. Some cells already hold stones ('o'), the rest are
// empty ('x'). One stone is put at a time into an empty cell. A cell may
// receive a stone iff at that moment
//   (a) the cells directly above and below it both hold stones, or
//   (b) the cells directly left and right of it both hold stones.
// Cells outside the board never hold a stone, so condition (a) is unavailable
// for rows 0 and 2, and condition (b) is unavailable for the corner cells.
// Count the number of orders of putting stones that fill the whole board,
// modulo 1e9+7.
//
// Derivation (this is the proof that the code below is correct):
//
// 1. A corner cell has neither a vertical pair nor a horizontal pair inside the
//    board, so it can never be filled. Hence all four corners must be 'o'.
// 2. Inside an empty cell of row 0 or row 2 only condition (b) can ever hold.
//    If two horizontally adjacent cells of row 0 are both empty, look at a
//    maximal run of >= 2 empty cells in that row: every cell of the run has at
//    least one empty horizontal neighbour, so none of them can ever be filled
//    (the run can never start). Hence rows 0 and 2 must contain no "xx".
// 3. Conversely, if the four corners are 'o' and rows 0/2 contain no "xx",
//    every empty cell of rows 0/2 has both horizontal neighbours occupied from
//    the very beginning, so those cells are "free": they may be placed at any
//    moment in any order. Every middle-row empty cell can be filled vertically
//    as soon as its column is fully occupied, therefore a valid order always
//    exists and the answer is non-zero.
// 4. Because cells of rows 0/2 are free, the board splits into independent
//    "blocks":
//      - a maximal run of consecutive columns whose middle cell is empty is one
//        block; its cells are the middle cells of those columns plus the empty
//        cells of rows 0/2 inside those columns;
//      - each empty cell of row 0/2 in a column whose middle cell is occupied
//        forms a block of its own (it is free and influences nothing).
//    Different blocks share no constraint, so the number of global orders is
//    (product of inner block orders) * (number of ways to interleave blocks),
//    the latter being the multinomial coefficient computed incrementally by
//    C(remaining cells, block size).
// 5. Inside one block, a middle cell of a column is filled either
//      V ("vertical"): after all empty cells of its own column (so it is the
//        last cell placed in that column), or
//      H ("horizontal"): after the middle cells of both neighbouring columns.
//    A sequence has a unique type assignment: V iff the cell is the last one
//    placed inside its own column. So summing over type patterns is exact, no
//    order is counted twice.
// 6. DP inside a block, columns processed left to right. Let S_i be the number
//    of cells in columns 0..i of the block, and j the rank (1-based) of the
//    middle cell m_i of column i among those S_i cells.
//      dpV[j]: number of arrangements with m_i at rank j, type V;
//      dpH[j]: number of arrangements with m_i at rank j, type H.
//    Column i holds c_i cells: m_i plus t_i = c_i-1 free cells. When m_i is put
//    at position k (1..c_i) inside its column, exactly a = j-k cells of the
//    previous prefix lie before it.
//      * type V (k = c_i): the t_i free cells are chosen among the j-1 slots
//        before m_i: C(j-1,t_i)*t_i! ways. Previous V gives no constraint;
//        previous H needs m_i before m_{i-1}, i.e. previous rank >= a+1.
//      * type H (k < c_i): needs previous V with previous rank <= a (m_{i-1}
//        before m_i) and at least one free cell after m_i. Ways: choose the
//        k-1 free cells before m_i, their order, the order of the cells after,
//        and their slots: C(t_i,k-1)*(k-1)!*(t_i-k+1)!*C(j-1,k-1)*C(S_i-j,t_i-k+1).
//    Prefix sums over j make every transition O(1); one block costs
//    O(length * 3*length) and the total is O(N^2).
// 7. Magnitudes: every stored value is < 1e9+7, every product used is at most
//    (1e9+6)*(3N) < 6e12 < 2^63, so plain 64-bit arithmetic modulo 1e9+7 is
//    enough; no 128-bit type is needed (the answer itself is only taken mod).

#include <bits/stdc++.h>
using namespace std;

namespace loj2731 {

static const long long MOD = 1000000007LL;
static const int MAXF = 6005;

static int N;
static string g[3];
static long long fact_[MAXF], invfact_[MAXF];

static long long power_mod(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// binomial C(n,k) mod MOD, 0 <= n <= 3N
static long long C(int n, int k) {
    if (k < 0 || n < 0 || k > n) return 0;
    return fact_[n] * invfact_[k] % MOD * invfact_[n - k] % MOD;
}

// c[i] = number of empty cells of block column i (1, 2 or 3).
// Returns the number of valid orders inside this block.
static long long solveBlock(const vector<int>& c) {
    int L = (int)c.size();
    if (L == 0) return 1;
    int S = 0;
    for (int i = 0; i < L; i++) S += c[i];
    vector<long long> V(S + 2, 0), H(S + 2, 0);
    vector<long long> nV(S + 2, 0), nH(S + 2, 0);
    vector<long long> pV(S + 2, 0), pH(S + 2, 0);

    // First column of the block: its left neighbour middle cell is occupied
    // ('o') or the block starts at the board edge (then c[0] = 1 and H is
    // impossible because both corner cells of that column are 'o').
    int c0 = c[0];
    long long f0 = fact_[c0 - 1];
    for (int k = 1; k <= c0; k++) {
        if (k == c0) V[k] = (V[k] + f0) % MOD;
        else H[k] = (H[k] + f0) % MOD;
    }
    int prevS = c0;

    for (int i = 1; i < L; i++) {
        int ci = c[i];
        int ti = ci - 1;
        int Si = prevS + ci;
        pV[0] = 0;
        pH[0] = 0;
        for (int j = 1; j <= prevS; j++) {
            pV[j] = (pV[j - 1] + V[j]) % MOD;
            pH[j] = (pH[j - 1] + H[j]) % MOD;
        }
        long long totV = pV[prevS];
        long long totH = pH[prevS];
        for (int j = 0; j <= Si; j++) { nV[j] = 0; nH[j] = 0; }
        for (int j = 1; j <= Si; j++) {
            for (int k = 1; k <= ci; k++) {
                int a = j - k;  // number of previous-prefix cells before m_i
                if (a < 0 || a > prevS) continue;
                if (k == ci) {
                    // type V: all t_i free cells of this column are before m_i
                    long long fac = C(j - 1, ti) * fact_[ti] % MOD;
                    long long acc = totV;
                    long long suf = (totH - pH[a] + MOD) % MOD; // ranks > a
                    acc = (acc + suf) % MOD;
                    nV[j] = (nV[j] + fac * acc) % MOD;
                } else {
                    // type H: previous middle before m_i, one free cell after
                    if (a == 0) continue;
                    long long fac = C(ti, k - 1) * fact_[k - 1] % MOD;
                    fac = fac * fact_[ti - (k - 1)] % MOD;
                    fac = fac * C(j - 1, k - 1) % MOD;
                    fac = fac * C(Si - j, ti - (k - 1)) % MOD;
                    nH[j] = (nH[j] + fac * pV[a]) % MOD;
                }
            }
        }
        for (int j = 0; j <= Si; j++) { V[j] = nV[j]; H[j] = nH[j]; }
        prevS = Si;
    }

    long long res = 0;
    for (int j = 0; j <= prevS; j++) res = (res + V[j] + H[j]) % MOD;
    return res % MOD;
}

long long solve(int n, const vector<string>& rows) {
    N = n;
    for (int r = 0; r < 3; r++) g[r] = rows[r];

    // necessity 1: all four corners are occupied
    if (g[0][0] == 'x' || g[0][N - 1] == 'x' ||
        g[2][0] == 'x' || g[2][N - 1] == 'x') return 0;
    // necessity 2: no two adjacent empty cells in row 0 or row 2
    for (int i = 1; i < N; i++) {
        if (g[0][i - 1] == 'x' && g[0][i] == 'x') return 0;
        if (g[2][i - 1] == 'x' && g[2][i] == 'x') return 0;
    }

    int K = 0;
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < N; c++)
            if (g[r][c] == 'x') K++;

    fact_[0] = 1;
    for (int i = 1; i <= 3 * N; i++) fact_[i] = fact_[i - 1] * i % MOD;
    invfact_[3 * N] = power_mod(fact_[3 * N], MOD - 2);
    for (int i = 3 * N; i >= 1; i--) invfact_[i - 1] = invfact_[i] * i % MOD;

    vector<long long> blockAns;
    vector<int> blockSz;
    vector<int> run;

    // Close the current run of middle-empty columns.
    // (C++11 lambda; the judge is compiled as C++14.)
    auto flushRun = [&]() {
        if (run.empty()) return;
        long long a = solveBlock(run);
        int s = 0;
        for (size_t i = 0; i < run.size(); i++) s += run[i];
        blockAns.push_back(a);
        blockSz.push_back(s);
        run.clear();
    };

    for (int c = 0; c < N; c++) {
        if (g[1][c] == 'o') {
            flushRun();
            if (g[0][c] == 'x') { blockAns.push_back(1); blockSz.push_back(1); }
            if (g[2][c] == 'x') { blockAns.push_back(1); blockSz.push_back(1); }
        } else {
            int cnt = 1;
            if (g[0][c] == 'x') cnt++;
            if (g[2][c] == 'x') cnt++;
            run.push_back(cnt);
        }
    }
    flushRun();

    long long res = 1;
    int remaining = K;
    for (size_t i = 0; i < blockAns.size(); i++) {
        res = res * blockAns[i] % MOD;
        res = res * C(remaining, blockSz[i]) % MOD;
        remaining -= blockSz[i];
    }
    return res % MOD;
}

}  // namespace loj2731

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> rows(3);
    char buf[6005];
    for (int r = 0; r < 3; r++) {
        if (scanf("%s", buf) != 1) return 0;
        rows[r] = buf;
    }
    printf("%lld\n", loj2731::solve(n, rows));
    return 0;
}
