/*
 * LOJ #10157 - "Yiben Tong 5.2, Example 5" - Palace Guards
 *
 * n <= 1500 vertices forming a rooted tree (the input gives, for every vertex,
 * its label, its guard cost and the list of its sons).  Placing a guard on a
 * vertex costs w[u] and covers u and every neighbour of u.  Cover every vertex
 * at minimum total cost.
 *
 * Sample: tree 1-(2,3,4), 2-(5,6), costs 30,16,5,4,11,5.
 * Guards on {2,3,4} cost 16+5+4 = 25 and cover everything, answer 25.
 *
 * ---------------------------------------------------------------------------
 * MODEL
 * ---------------------------------------------------------------------------
 * A guard on u covers exactly {u} U parent(u) U sons(u), so the task is the
 * MINIMUM WEIGHT DOMINATING SET of a tree (weights = guard costs).  The answer
 * is not a vertex cover: a vertex may be covered by its parent, by a son, or by
 * itself, and the cost is paid only by vertices that actually hold a guard.
 *
 * ---------------------------------------------------------------------------
 * THREE STATES (the only way a vertex can be covered)
 * ---------------------------------------------------------------------------
 * A[u] = min cost of the subtree of u when u HOLDS a guard.
 * B[u] = min cost of the subtree of u when u holds NO guard and is covered by
 *        at least one of its sons (that son holds a guard).
 * C[u] = min cost of the subtree of u when u holds NO guard and is NOT covered
 *        from inside its subtree; the only remaining possible cover is the
 *        parent of u, so the parent is REQUIRED to hold a guard.  C is a
 *        promise that is discharged one level above, when the parent is in A.
 *
 * Exhaustiveness: the neighbours of u in a tree are exactly its parent and its
 * sons, hence any feasible placement puts u in exactly one of
 *   (i) u holds a guard                                   -> A
 *   (ii) some son holds a guard (covers u)                -> B
 *   (iii) u is covered by its parent                       -> C
 * (if u holds a guard it is A even when a neighbour would also cover it; the
 * classification is a property of the placement, not of one covering edge).
 * For the root, (iii) is impossible.
 *
 * ---------------------------------------------------------------------------
 * TRANSITIONS AND WHY EACH CHILD STATE IS ALLOWED
 * ---------------------------------------------------------------------------
 * A[u] = w[u] + sum over sons v of min(A[v], B[v], C[v]).
 *   u holds a guard, so the guard of u covers v; therefore v may be C (waiting
 *   for the guard of its parent u), may be B, or may be A.  All three allowed.
 *
 * B[u] = sum over sons v of min(A[v], B[v])
 *        + min over sons v of ( A[v] - min(A[v], B[v]) ).
 *   u holds no guard, so v cannot wait for u: C[v] is forbidden, v is A or B.
 *   u must be covered, i.e. at least one son is in A.  Start from the cheapest
 *   independent choice per son (the sum) and force one son to switch from
 *   min(A,B) to A; the cheapest such extra is exactly the min of the deltas.
 *   The delta A[v]-min(A[v],B[v]) is >= 0 because min <= A, so this never
 *   silently lowers the cost; when a son already needs a guard (A[v] <= B[v])
 *   the delta is 0 and u is covered "for free" by that son.
 *
 * C[u] = sum over sons v of min(A[v], B[v]).
 *   u holds no guard and u is covered by its parent; the sons may not wait for
 *   u either (u has no guard), so again only A[v] or B[v] are legal.
 *
 * Answer at the root r: min(A[r], B[r]); C[r] is impossible (no parent).
 * n = 1 is handled naturally: A = w[1], B = +INF, answer = w[1].
 *
 * ---------------------------------------------------------------------------
 * CORRECTNESS PROOF (sketch, induction on subtree height)
 * ---------------------------------------------------------------------------
 * (=>) Take any feasible placement S (a dominating set) and classify every
 *      vertex top-down by the three rules.  For a vertex in A the son states
 *      used are legal in A's transition; a vertex not in S is covered by a son
 *      (B) or by its parent (C); in the B case at least one son is in A, so the
 *      delta term is available; in the C case the parent is in S (A), which is
 *      legal.  The DP value of the root therefore equals the cost of S, so the
 *      DP optimum is <= OPT.
 * (<=) Conversely every DP assignment names a set S = {u : u is A}.  Every
 *      vertex is A (in S), B (its covering son is in S), or C (its parent is A,
 *      hence in S); so S is a dominating set and the DP value is its cost, so
 *      DP optimum >= OPT.  Equality follows, and the answer is OPT.
 * Thus the DP is both sound and complete; there is no tie-breaking issue, the
 * output is a single integer.
 *
 * ---------------------------------------------------------------------------
 * INFINITY / OVERFLOW / INPUT ROBUSTNESS
 * ---------------------------------------------------------------------------
 * The statement omits the bound on k, so costs are read into signed 64-bit and
 * all DP arithmetic is done in __int128: with n <= 1500 the total is at most
 * 1500 * (2^63 - 1) < 2^74, far below 2^127.  No clamp and no overflow.
 * INF = 2^120 is used only for B of a leaf.  It is never added to anything:
 *   - A sums min(A,B,C) and A[v] is always finite (a guard is always possible);
 *   - C sums min(A,B), also finite;
 *   - B is sum + delta only when the vertex has a son, and then delta is finite.
 * So a sentinel can never leak into a real sum; the printing routine is never
 * handed a negative or sentinel value.
 *
 * The root is found as the unique vertex that is nobody's son, so the order of
 * the input lines and the root label do not matter (the sample uses root 1).
 *
 * Complexity: O(n) time, O(n) memory.  Recursion depth <= n <= 1500.
 *
 * ---------------------------------------------------------------------------
 * SUBTASK COVERAGE TABLE
 * ---------------------------------------------------------------------------
 * The judge has no subtasks; the statement only fixes n <= 1500.  Tested
 * families (each against an independent oracle except where noted):
 *   1) n = 1:                 closed form = w[1].
 *   2) n = 2:                 closed form = min(w1,w2).
 *   3) chain, n <= 12:        subset enumeration oracle (2^n).
 *   4) star, n <= 12:         subset enumeration oracle.
 *   5) random tree, n <= 12:  subset enumeration oracle, random labels/order.
 *   6) random tree, n <= 16:  subset enumeration oracle.
 *   7) chain, n = 1500:       independent linear DP over (x[i-1],x[i]) pairs.
 *   8) star, n = 1500:        closed form min(center, sum of leaves).
 *   9) max-size chain/star/random/binary, ASan+UBSan, and timing/memory.
 */
#include <bits/stdc++.h>
using namespace std;

typedef __int128 i128;

static const int MAXN = 1505;
static const i128 INF = (i128)1 << 120;

int n;
long long w[MAXN];
vector<int> son[MAXN];
bool is_son[MAXN];          /* true if some line lists this vertex as a son */
i128 A[MAXN], B[MAXN], C[MAXN];

static void dfs(int u) {
    i128 sum_abc = 0;       /* sum of min(A,B,C) over sons */
    i128 sum_ab = 0;        /* sum of min(A,B)   over sons */
    i128 best_delta = INF;  /* min of A - min(A,B) over sons */
    bool has_son = false;

    for (size_t i = 0; i < son[u].size(); ++i) {
        int v = son[u][i];
        dfs(v);
        has_son = true;
        i128 ab = min(A[v], B[v]);
        i128 abc = min(ab, C[v]);
        sum_abc += abc;
        sum_ab += ab;
        i128 delta = A[v] - ab;
        if (delta < best_delta) best_delta = delta;
    }

    A[u] = (i128)w[u] + sum_abc;          /* u holds a guard                  */
    C[u] = sum_ab;                        /* u waits for the guard of parent  */
    B[u] = has_son ? sum_ab + best_delta  /* some son covers u                */
                   : INF;                 /* a leaf cannot be covered below   */
}

static void print_i128(i128 x) {
    if (x == 0) {
        putchar('0');
        putchar('\n');
        return;
    }
    char buf[48];
    int len = 0;
    while (x > 0) {
        buf[len++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (len > 0) putchar(buf[--len]);
    putchar('\n');
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int line = 0; line < n; ++line) {
        int id, m;
        long long k;
        if (scanf("%d %lld %d", &id, &k, &m) != 3) return 0;
        w[id] = k;
        for (int j = 0; j < m; ++j) {
            int c;
            if (scanf("%d", &c) != 1) return 0;
            son[id].push_back(c);
            is_son[c] = true;
        }
    }

    int root = 1;
    for (int i = 1; i <= n; ++i) {
        if (!is_son[i]) {
            root = i;
            break;
        }
    }

    dfs(root);
    print_i128(min(A[root], B[root]));
    return 0;
}
