// LibreOJ #3002 (api id 3002) - JOISC 2015 Day 3 T2 "Card Game Is Great Fun"
// checker: lines, fileIo: empty (no freopen), time 3000 ms, N <= 500.
//
// ---------------------------------------------------------------------------
// PROBLEM
// A stack of N cards, card i (from the top) has suit C_i, rank A_i, value V_i.
// Each move: take the current 1st or the current 3rd card from the top; the
// card taken must match the previously taken card in SUIT or in RANK (the very
// first move is free). Maximise the total value of the cards taken. You may
// stop at any time.
//
// ---------------------------------------------------------------------------
// STEP 1 - shape of the remaining stack
// Only positions 1 and 3 of the current stack may be removed, so the set of
// remaining cards always looks like
//      {u, v} U [c .. N]      with u < v < c
// ("the front pair" (u,v) plus an untouched suffix starting at c), and each
// move advances c by exactly one:
//   * take position 3 (= card c):   (u,v,c) -> (u,v,c+1)
//   * take position 1 (= card u):   (u,v,c) -> (v,c,c+1)
// (the old front is gone, the old v becomes 1st, and c becomes the new 2nd,
// so the two front cards are again the two smallest untaken indices).
// Hence c = 3 + (number of moves already made), and the state (u,v,c) is a
// triple with u < v < c.
//
// STEP 2 - the one thing the state does not remember: the last card taken
// Matching only looks at the previous card.  A state (u,v,c) that was reached
// by "take card c-1" has last = c-1; a state that was reached by "take an old
// front card" has c = v+1 and last = some p < u (the card that was popped).
// Therefore two kinds of states suffice:
//   A(u,v)  : next fresh card is c, last taken = c-1   (v < c)
//   B(u,p)  : next fresh card is c, front pair is (u, c-1), last taken = p
//             (p < u < c-1; this is exactly "we just popped an old card")
// Both are O(N^2) per layer c, and the whole DP over c = 4..N+1 is O(N^3)
// states with 2 transitions each -> about 4.1e7 states for N = 500.
//
//   transition from A(u,v) at layer c:
//       take fresh c  if match(c, c-1)  -> A(u,v)  at layer c+1   + V[c]
//       take old   u  if match(u, c-1)  -> B(v,u)  at layer c+1   + V[u]
//   transition from B(u,p) at layer c (front pair (u,c-1)):
//       take fresh c  if match(c, p)    -> A(u,c-1) at layer c+1  + V[c]
//       take old   u  if match(u, p)    -> B(c-1,u) at layer c+1  + V[u]
//
// STEP 3 - tail
// When c = N+1 there is no fresh card left; the remaining stack is just the
// front pair, and only position 1 can be taken, at most twice:
//   A(u,v), last = N   : (stop) | take u if match(u,N) | then v if match(v,u)
//   B(u,N), last = p   : (stop) | take u if match(u,p) | then N if match(N,u)
// The answer is the maximum over every reachable state (we may stop anytime).
// N = 1 and N = 2 have no position-3 move at all: take card 1 (always allowed
// as the first move), then card 2 only if it matches card 1.
//
// ---------------------------------------------------------------------------
// SUBTASK COVERAGE (N <= 20 : 10 pt | N <= 50 : 15 pt | no extra limit : 75 pt)
//   all three subtasks are covered by the same O(N^3) DP, O(N^2) memory.
//   Answer fits in 64 bit (500 * 1e6 = 5e8, long long used anyway).
//
// Verification: 2 official samples byte-exact, exhaustive brute force
// (state = remaining-set + last card) on all random small cases, plus ASan and
// UBSan runs at N = 500.
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll NEG = -(ll)1e18;

static const int MAXN = 505;
static int C[MAXN], RA[MAXN];
static ll V[MAXN];
static ll A[MAXN][MAXN], B[MAXN][MAXN], NA[MAXN][MAXN], NB[MAXN][MAXN];

static inline bool mch(int i, int j) { return C[i] == C[j] || RA[i] == RA[j]; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d %d %lld", &C[i], &RA[i], &V[i]) != 3) return 0;
    }
    if (n == 1) {
        printf("%lld\n", V[1]);
        return 0;
    }
    if (n == 2) {
        // only the first card can ever be taken from position 1, then card 2
        ll ans = V[1];
        if (mch(2, 1)) ans += V[2];
        printf("%lld\n", ans);
        return 0;
    }

    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= n + 1; j++) A[i][j] = B[i][j] = NEG;

    // first move: take card 3 (fresh) or card 1 (old front)
    A[1][2] = V[3];   // layer c = 4, last = 3 = c-1
    B[2][1] = V[1];   // layer c = 4, front pair (2,3), last = 1

    ll ans = 0;
    for (int c = 4; c <= n; c++) {
        // clear the next layer inside the ranges that will be used
        for (int u = 1; u <= c; u++)
            for (int v = u + 1; v <= c + 1; v++) NA[u][v] = NEG;
        for (int u = 2; u <= c; u++)
            for (int p = 1; p < u; p++) NB[u][p] = NEG;

        // A-states: front pair (u,v), next fresh = c, last = c-1
        for (int u = 1; u < c; u++) {
            for (int v = u + 1; v < c; v++) {
                ll cur = A[u][v];
                if (cur <= NEG / 2) continue;
                if (cur > ans) ans = cur;
                if (mch(c, c - 1) && cur + V[c] > NA[u][v]) NA[u][v] = cur + V[c];
                if (mch(u, c - 1) && cur + V[u] > NB[v][u]) NB[v][u] = cur + V[u];
            }
        }
        // B-states: front pair (u, c-1), last = p
        for (int u = 2; u < c - 1; u++) {
            for (int p = 1; p < u; p++) {
                ll cur = B[u][p];
                if (cur <= NEG / 2) continue;
                if (cur > ans) ans = cur;
                if (mch(c, p) && cur + V[c] > NA[u][c - 1]) NA[u][c - 1] = cur + V[c];
                if (mch(u, p) && cur + V[u] > NB[c - 1][u]) NB[c - 1][u] = cur + V[u];
            }
        }
        for (int u = 1; u <= c; u++)
            for (int v = u + 1; v <= c + 1; v++) A[u][v] = NA[u][v];
        for (int u = 2; u <= c; u++)
            for (int p = 1; p < u; p++) B[u][p] = NB[u][p];
    }

    // layer c = N+1 : no fresh card, only the two front cards are left
    for (int u = 1; u <= n; u++) {
        for (int v = u + 1; v <= n; v++) {
            ll cur = A[u][v];
            if (cur <= NEG / 2) continue;
            if (cur > ans) ans = cur;
            if (mch(u, n)) {
                if (cur + V[u] > ans) ans = cur + V[u];
                if (mch(v, u) && cur + V[u] + V[v] > ans) ans = cur + V[u] + V[v];
            }
        }
    }
    for (int u = 1; u < n; u++) {
        for (int p = 1; p < u; p++) {
            ll cur = B[u][p];
            if (cur <= NEG / 2) continue;
            if (cur > ans) ans = cur;
            if (mch(u, p)) {
                if (cur + V[u] > ans) ans = cur + V[u];
                if (mch(n, u) && cur + V[u] + V[n] > ans) ans = cur + V[u] + V[n];
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
