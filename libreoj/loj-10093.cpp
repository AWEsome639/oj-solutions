// LibreOJ #10093  "Network Protocols" (book 3.5 exercise 1, original: IOI 1996 Network)
// Tarjan SCC + condensation DAG.
// ---------------------------------------------------------------------------
// Model: directed graph, edge u -> v means school u supports school v.
// Software propagates along directed edges.
//
// Task a: minimum number of schools that must be seeded directly.
//   Answer = number of SCCs with in-degree 0 in the condensation ("sources").
//   Lower bound: a source SCC has no incoming edge from another SCC, so no
//     outside school can ever push the software into it; at least one vertex
//     of every source SCC must be seeded.
//   Upper bound: seed one vertex in each source SCC. Every SCC is reachable
//     from some source SCC (start anywhere and keep walking backwards along
//     incoming edges across the DAG; it stops at a source), hence every
//     vertex receives the software. So the bound is tight.
//
// Task b: minimum number of new support relations so that seeding ONE school
//   is enough, i.e. the graph becomes strongly connected.
//   Answer = max(a, b) where a = #source SCCs, b = #sink SCCs,
//   EXCEPT when there is exactly one SCC, where the answer is 0
//   (the graph is already strongly connected; max(1,1) would over-count).
//   Lower bound: after the additions the condensation is one node, so every
//     original source must receive an incoming edge crossing SCC boundaries
//     and every original sink must receive an outgoing one; one new edge has
//     one head and one tail, hence >= max(a, b) edges.
//   Upper bound: order the a sources and the b sinks and link them in a
//     cycle (sink_i -> source_{i+1}); with k = max(a, b) edges every source
//     gets an incoming and every sink an outgoing crossing edge, which makes
//     the condensation strongly connected (standard construction). When there
//     is a single SCC nothing is needed. Hence the formula is exact.
//   The special case and the formula were checked by brute force over all
//   digraphs with n <= 4 and random digraphs with n = 5 (oracle enumerates
//   every set of added edges by increasing size; see stress notes).
//
// Complexity: O(n + m) time (n <= 100 per statement), O(n + m) memory.
// fileIo is empty for this problem, so no freopen.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>

namespace {

std::vector<std::vector<int> > g;  // adjacency list, vertices 1..n
std::vector<int> dfn;              // discovery time
std::vector<int> low;              // lowest reachable discovery time
std::vector<int> comp;             // SCC id of each vertex
std::vector<int> stk;              // Tarjan stack
std::vector<char> onStack;         // membership in Tarjan stack
int timer = 0;
int compCnt = 0;

// Recursive Tarjan. The statement guarantees n <= 100, so the recursion depth
// is at most 100; ASan/UBSan runs at n = 100 confirm there is no overflow.
void tarjan(int u) {
    dfn[u] = low[u] = ++timer;
    stk.push_back(u);
    onStack[u] = 1;
    for (std::size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i];
        if (!dfn[v]) {
            tarjan(v);
            if (low[v] < low[u]) low[u] = low[v];
        } else if (onStack[v]) {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
    if (low[u] == dfn[u]) {
        for (;;) {
            int w = stk.back();
            stk.pop_back();
            onStack[w] = 0;
            comp[w] = compCnt;
            if (w == u) break;
        }
        ++compCnt;
    }
}

}  // namespace

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    g.assign(n + 1, std::vector<int>());
    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    comp.assign(n + 1, -1);
    onStack.assign(n + 1, 0);

    // Each school lists its supported schools terminated by 0.
    // Reading token by token (line structure is irrelevant) accepts any
    // whitespace layout; a lone "0" line simply adds no edge.
    for (int i = 1; i <= n; ++i) {
        int x;
        while (scanf("%d", &x) == 1 && x != 0) {
            g[i].push_back(x);
        }
    }

    for (int u = 1; u <= n; ++u) {
        if (!dfn[u]) tarjan(u);
    }

    std::vector<int> indeg(compCnt, 0), outdeg(compCnt, 0);
    for (int u = 1; u <= n; ++u) {
        for (std::size_t i = 0; i < g[u].size(); ++i) {
            int v = g[u][i];
            if (comp[u] != comp[v]) {
                ++outdeg[comp[u]];
                ++indeg[comp[v]];
            }
        }
    }

    int sources = 0, sinks = 0;
    for (int c = 0; c < compCnt; ++c) {
        if (indeg[c] == 0) ++sources;
        if (outdeg[c] == 0) ++sinks;
    }

    int taskA = sources;
    int taskB = (compCnt == 1) ? 0 : (sources > sinks ? sources : sinks);

    printf("%d\n%d\n", taskA, taskB);
    return 0;
}
