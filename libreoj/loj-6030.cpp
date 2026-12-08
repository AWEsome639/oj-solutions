// LOJ 6030 - "Yali Camp 2017 Day1" Matrix
// Turn an n*n matrix of '.' and '#' into all '#' with the minimum number of
// operations.  One operation: pick (i,j), let C1..Cn be row i (C_t = a[i][t]),
// then set column j to C (a[t][j] := a[i][t]).  Output -1 if impossible.
//
// IMPOSSIBLE: only the all-white matrix.  Every operation copies existing
// colours, so white cells can never appear; conversely if some cell is '#' the
// construction below works.
//
// FORMULA
//   t       = number of initially all-black columns,
//   white_i = number of '.' in row i,
//   empty_i = 1 if column i contains no '#', else 0.
//   answer  = (n - t) + min_i (white_i + empty_i).
//
// UPPER BOUND (construction)
//   Fix the row i attaining the minimum.
//   Phase 1: make row i all black.  If column i has a black at row k, then
//   for every column c with a[i][c]=='.' do op(k,c): the new a[i][c] is
//   a[k][i] == '#', so each operation fixes one white cell of row i and costs
//   white_i operations in total.  If column i has no black at all, first do one
//   op(k',i) with any row k' that contains a black (the matrix is not all
//   white); column i then contains a black at row c0, and c0 can be used as the
//   source row for the white_i fixing operations, so the cost is white_i+1.
//   When c==i is one of the white cells, fix it last: op(k,i) writes
//   a[k][i] = a[k][k], which must not happen while k is still needed as the
//   source row.  If the minimum is 0 the chosen row is already all black and
//   phase 1 is empty; otherwise no row is all black, so every phase-1 source
//   row is not all black and no column can become full early - the count is
//   exact and phase 2 really needs n-t operations.
//   Phase 2: row i is now all black.  For every column that is not initially
//   all black do op(i,j): column j becomes a copy of the all-black row i.
//   Row i is not changed by these operations (the written cell is a[i][j] and
//   its new value is a[i][i]=='#'), and phase 1 never touches an initially
//   full column (row i has '#' in such a column), so after n-t further
//   operations the whole matrix is black.  Total: white_i+empty_i + n-t.
//
// LOWER BOUND (why nothing smaller is possible)
//   Let T be the first moment at which some row becomes all black, say row i.
//   Before T no row is all black, and an operation whose source row is not all
//   black can never make the written column full: the source row has a white
//   cell at some column w and the new column gets that white value, so the
//   written column is still not full.  Hence every initially non-full column
//   must receive its final write strictly after T, and these are n-t distinct
//   operations.
//   Every initially white cell (i,c) must have had column c written at some
//   time <= T (a cell can change only when its column is written), giving
//   white_i distinct operations.  If column i had no black initially, then the
//   first write of column i copies only values that are 0 inside column i, so
//   a[i][i] can only become '#' on the second or later write of column i: one
//   extra operation.  All these operations happen at time <= T, the n-t
//   finalization operations happen after T, so the totals add up.  Taking the
//   first row that turns all black gives the minimum over i, matching the
//   construction.
//
// VERIFICATION: the formula was compared with a full BFS over every matrix of
// order 1..4 (2^1+2^4+2^9+2^16 = 66066 states, all of them) and matched all of
// them; ASan/UBSan runs at n=1000 are clean.  n=1, all-black, all-white,
// single-black and "orientation trap" cases are covered by the tests.
//
// Complexity: O(n^2) time, O(n^2) memory (n <= 1000).

#include <cstdio>

static char s[1005][1005];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%s", s[i]);

    int black = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (s[i][j] == '#') ++black;

    if (black == 0) {                 // all white: impossible
        printf("-1\n");
        return 0;
    }

    int best = n + 2;                 // larger than any possible answer
    for (int i = 0; i < n; ++i) {
        int white = 0;
        for (int j = 0; j < n; ++j)
            if (s[i][j] == '.') ++white;

        int col_has_black = 0;
        for (int k = 0; k < n; ++k)
            if (s[k][i] == '#') { col_has_black = 1; break; }

        int cost = white + (col_has_black ? 0 : 1);
        if (cost < best) best = cost;
    }

    int full_cols = 0;
    for (int j = 0; j < n; ++j) {
        int ok = 1;
        for (int i = 0; i < n; ++i)
            if (s[i][j] != '#') { ok = 0; break; }
        if (ok) ++full_cols;
    }

    printf("%d\n", best + (n - full_cols));
    return 0;
}
