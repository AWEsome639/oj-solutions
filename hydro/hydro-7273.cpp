// Hydro 7273 / luogu#P3243  [HNOI2015] Dish Making  (AC solution)
//
// ---------------------------------------------------------------------------
// Statement (compressed)
//   n dishes numbered 1..n, m constraints (x,y): dish x must be cooked before
//   dish y.  Among all sequences satisfying every constraint, choose the one
//   that serves the high quality dishes as early as possible in this precise
//   sense:
//        minimize pos[1]; subject to that minimize pos[2];
//        subject to that minimize pos[3]; ... and so on.
//   If no valid sequence exists print "Impossible!".
//   t test cases (t <= 3), n,m <= 1e5 in every test case.
//
// ---------------------------------------------------------------------------
// Derivation
//
// Notation: solution = a permutation A of 1..n with pos[x] < pos[y] for every
// constraint (x,y).  The objective is lexicographic minimization of the vector
//     K(A) = (pos[1], pos[2], ..., pos[n]).
// K(A) determines A uniquely, so the optimum is unique.
//
// Step 1 -- decide the sequence from the BACK, not from the front.
//   A from-the-front greedy ("among all currently available dishes take the
//   smallest one") is wrong, and the statement's own examples show that the
//   criterion is about the *priority order of dish numbers*, not about the
//   lexicographic order of the written sequence.  The last dish, on the other
//   hand, is forced in a very useful way: it must have no successor left.
//
// Step 2 -- Lemma.  In an optimal A the last dish is the LARGEST sink.
//   Proof.  The last dish u of any valid A is a sink of the graph (nothing can
//   follow it).  Let v be the largest sink and assume v != u, so u < v.
//   Move v to the end and keep the relative order of all other dishes: this is
//   still valid, because v has no successor at all.  Compare K before/after.
//   Dishes that change position are: v (moved later, position n), and every
//   dish that used to sit after v's old slot, all of which move one slot
//   earlier -- in particular the old last dish u.  So the set of changed
//   dishes contains u < v, hence the SMALLEST index whose position changed is
//   some m < v, and pos[m] decreased (m != v was not moved later).  The two
//   vectors K first differ at index m, where the new one is smaller, so the new
//   order is strictly better and A was not optimal.  Contradiction.  QED
//
// Step 3 -- Induction.  After fixing the last dish v, the previous n-1 slots
//   form the very same problem on the graph with v deleted (pos[v] is fixed, so
//   the remaining coordinates of K are exactly the induced objective on the
//   remaining dishes).  Therefore: repeat Step 2 -> in the reversed order the
//   dish numbers are non-increasing choices, i.e. take the MAXIMUM sink each
//   time, then reverse the produced list.
//
// Step 4 -- Implementation.  Work on the reversed graph
//       rev[j] = { i : constraint (i,j) },   edges j -> i
//   Then the in-degree of x in the reversed graph equals the out-degree of x in
//   the original graph, so "x is a sink of the original graph" == in-degree 0
//   here.  A max-heap gives the largest available sink in O(log n).
//   A plain Kahn sweep also detects cycles: if fewer than n dishes were
//   emitted, no topological order exists -> "Impossible!".
//   Duplicate constraints are harmless (each duplicated edge is counted and
//   decremented once).  A self loop (x,x) leaves x with in-degree >= 1 forever,
//   so it is reported as a cycle without any special case.
//
// Complexity: O((n + m) log n) time, O(n + m) memory, no recursion.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <queue>
#include <algorithm>

static const int MAXN = 100005;   // n <= 1e5, m <= 1e5

static int head[MAXN];            // forward-star adjacency of the reversed graph
static int nxt[MAXN];             // next edge with the same tail
static int to[MAXN];              // head of the edge
static int indeg[MAXN];           // in-degree inside the reversed graph
static int res[MAXN];             // emitted (reversed) order

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t-- > 0) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) return 0;

        memset(head, -1, sizeof(int) * (size_t)(n + 1));
        memset(indeg, 0, sizeof(int) * (size_t)(n + 1));
        int ecnt = 0;

        for (int k = 0; k < m; ++k) {
            int x, y;
            if (scanf("%d %d", &x, &y) != 2) return 0;
            // constraint x before y  ->  reversed edge y -> x
            to[ecnt] = x;
            nxt[ecnt] = head[y];
            head[y] = ecnt++;
            ++indeg[x];               // = number of constraints with x on the left
        }

        std::priority_queue<int> pq;  // max-heap of currently free sinks
        for (int v = 1; v <= n; ++v)
            if (indeg[v] == 0) pq.push(v);

        int cnt = 0;
        while (!pq.empty()) {
            int v = pq.top();
            pq.pop();
            res[cnt++] = v;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (--indeg[w] == 0) pq.push(w);
            }
        }

        if (cnt < n) {
            puts("Impossible!");
            continue;
        }
        // res holds the order built from the back; the answer is its reverse
        for (int i = 0; i < cnt; ++i) {
            printf("%d", res[cnt - 1 - i]);
            putchar(i + 1 == cnt ? '\n' : ' ');
        }
        if (cnt == 0) putchar('\n');   // defensive: n == 0 would still print one line
    }
    return 0;
}
