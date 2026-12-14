/* luogu P6145 [USACO20FEB] Timeline G   (Hydro pid 10162)
 *
 * Model.  Let t_i be the day of the i-th milking.  The statement gives
 *      t_i >= S_i                     (lower bounds), and
 *      t_b >= t_a + x                 (one constraint per memory (a,b,x)).
 * All memories are guaranteed consistent; because x >= 1, a cycle would
 * force t_a > t_a, so the constraint graph is a DAG.
 *
 * Why one topological pass is enough.  The feasible set is closed under
 * componentwise maximum, and also under componentwise minimum (for a
 * constraint zb-za>=x: if z_i=min(x_i,y_i) and z_j=min(x_j,y_j), one of
 * the two inputs supplies each endpoint, and the needed inequality is
 * inherited from that input).  Hence a unique pointwise-minimum schedule
 * exists, and it is exactly the least fixed point of
 *      t_b = max(t_b, t_a + x)   over all memories.
 * If we pop vertices in topological order, every predecessor of a vertex
 * already holds its final value when the vertex is popped, so each edge
 * is relaxed exactly once with the final t_a; no repeated passes needed.
 * Kahn's algorithm produces that order in O(N + C) time / memory.
 * (A plain loop i=1..N is wrong: an edge may go from a bigger index to a
 *  smaller one, so the source has to wait for its own predecessors.)
 */
#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n, c;
    long long m;
    if (scanf("%d %lld %d", &n, &m, &c) != 3) return 0;
    vector<long long> t(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &t[i]);   /* t_i >= S_i */

    vector<int> head(n + 1, -1), nxt(c), to(c), indeg(n + 1, 0);
    vector<long long> w(c);
    for (int i = 0; i < c; ++i) {
        int a, b;
        long long x;
        scanf("%d %d %lld", &a, &b, &x);                 /* t_b >= t_a + x */
        to[i] = b;
        w[i] = x;
        nxt[i] = head[a];
        head[a] = i;
        ++indeg[b];
    }

    vector<int> q(n);
    int qh = 0, qt = 0;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0) q[qt++] = i;

    while (qh < qt) {
        int u = q[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            long long cand = t[u] + w[e];
            if (cand > t[v]) t[v] = cand;
            if (--indeg[v] == 0) q[qt++] = v;
        }
    }

    for (int i = 1; i <= n; ++i) printf("%lld\n", t[i]);
    return 0;
}
