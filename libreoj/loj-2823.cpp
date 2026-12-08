// =====================================================================
// LOJ #2823  "Three Friends"  (BalticOI 2014 Day 1, task 2)
// displayId == API id == 2823
// ---------------------------------------------------------------------
// Model
//   There is a string S of length L.  Let T = S + S (length 2L).  One
//   arbitrary character is inserted into T, producing U (length
//   N = 2L + 1).  Given U, reconstruct S.
//     * impossible            -> print "NOT POSSIBLE"
//     * two different S work  -> print "NOT UNIQUE"
//     * exactly one S works   -> print that S
//
// Key observation: there are at most TWO candidate strings
//   N must be odd; let L = (N - 1) / 2.  Suppose the inserted character
//   sits at position p of U, and let R be U with that character deleted;
//   then R = S + S.
//     * If p <= L, deleting it never moves U[L+1..2L], hence
//           R[L..2L-1] = U[L+1..2L] = S,
//       so S = U[L+1..2L]   (call it Sright).
//     * If p >  L, deleting it never moves U[0..L-1], hence
//           R[0..L-1]  = U[0..L-1]  = S,
//       so S = U[0..L-1]    (call it Sleft).
//   Therefore any feasible S equals Sleft or Sright, and no third
//   candidate exists.  (p = L belongs to both cases and is consistent.)
//
// Feasibility test
//   Sleft  is feasible  <=>  U[L..2L] turns into Sleft  after deleting
//   exactly one character.
//   Sright is feasible  <=>  U[0..L]  turns into Sright after deleting
//   exactly one character.
//   "a (length m+1) turns into b (length m) after deleting one char"
//   is decided greedily in O(m): scan the common prefix; at the first
//   mismatch the deleted character is forced to be a[i] (deleting any
//   later character leaves a[i] in place, and it can never be matched
//   again anyway); skip a[i] and require the remaining suffixes to be
//   equal.  If the whole prefix matches, the extra character is a's
//   last one, which is also accepted.
//
// Final answer
//   * N even or N < 3                     -> NOT POSSIBLE
//   * neither candidate feasible          -> NOT POSSIBLE
//   * both feasible and Sleft != Sright   -> NOT UNIQUE
//   * otherwise the unique feasible S is printed.
//
// Complexity
//   O(N) time, O(N) memory (the input buffer only).  N <= 2,000,001.
//
// Subtask coverage (judgeInfo.subtasks, scoringType = GroupMin)
//   #1  35 pts  2 <= N <= 2001        covered: O(N) time
//   #2  65 pts  2 <= N <= 2000001     covered: O(N) time, static 2 MiB
//   Both groups run the same code; there are no special branches.
//
// Judge facts
//   checker = {"type":"lines"} (not SPJ), no fileIo (standard I/O),
//   timeLimit 500 ms, memoryLimit 256 MiB.
// =====================================================================
#include <cstdio>
#include <cstring>

static const int MAXN = 2000005;      // N <= 2,000,001
static char inBuf[MAXN + 64];         // "N\n" + N chars + newline + NUL
static char *U = 0;                   // the string, inside inBuf
static int n = 0;                     // actual string length

static bool isSpaceCh(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t' ||
           c == '\v' || c == '\f';
}

// Does a[0..alen-1] become b[0..blen-1] after deleting exactly one char?
// Requires alen == blen + 1.
static bool oneDeletionTurnsInto(const char *a, int alen,
                                 const char *b, int blen) {
    int i = 0, j = 0;
    while (i < alen && j < blen && a[i] == b[j]) {
        ++i;
        ++j;
    }
    // alen == blen + 1 and i == j here, so i == alen is impossible; the
    // guard only protects against a caller mistake (defensive).
    if (i >= alen) return false;
    ++i;                              // delete a[i]: the forced choice
    while (i < alen && j < blen) {
        if (a[i] != b[j]) return false;
        ++i;
        ++j;
    }
    return i == alen && j == blen;
}

int main() {
    size_t got = fread(inBuf, 1, sizeof(inBuf) - 1, stdin);
    inBuf[got] = '\0';

    // Parse the declared N (only its digits are consumed; the real
    // string length is used below, which is identical for valid input
    // and keeps every access inside the buffer).
    size_t pos = 0;
    while (pos < got && isSpaceCh(inBuf[pos])) ++pos;
    long long declaredN = 0;
    while (pos < got && inBuf[pos] >= '0' && inBuf[pos] <= '9') {
        if (declaredN < 100000000LL)
            declaredN = declaredN * 10 + (inBuf[pos] - '0');
        ++pos;
    }
    (void)declaredN;
    while (pos < got && isSpaceCh(inBuf[pos])) ++pos;

    U = inBuf + pos;
    size_t len = 0;
    while (pos + len < got && !isSpaceCh(U[len])) ++len;
    n = (int)len;

    if (n < 3 || (n & 1) == 0) {
        fputs("NOT POSSIBLE\n", stdout);
        return 0;
    }
    int L = (n - 1) / 2;

    // Sleft  = U[0..L-1]     <- require U[L..2L]   minus one char == Sleft
    // Sright = U[L+1..2L]    <- require U[0..L]    minus one char == Sright
    bool okLeft  = oneDeletionTurnsInto(U + L, L + 1, U, L);
    bool okRight = oneDeletionTurnsInto(U, L + 1, U + L + 1, L);

    if (!okLeft && !okRight) {
        fputs("NOT POSSIBLE\n", stdout);
    } else if (okLeft && okRight) {
        if (memcmp(U, U + L + 1, (size_t)L) == 0) {
            fwrite(U, 1, (size_t)L, stdout);
            putchar('\n');
        } else {
            fputs("NOT UNIQUE\n", stdout);
        }
    } else if (okLeft) {
        fwrite(U, 1, (size_t)L, stdout);
        putchar('\n');
    } else {
        fwrite(U + L + 1, 1, (size_t)L, stdout);
        putchar('\n');
    }
    return 0;
}
