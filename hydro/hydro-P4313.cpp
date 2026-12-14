/*
 * Arts/Science Division (Luogu P4313)
 * Hydro pid: luogu-P4313 (internal id 8340)
 *
 * Problem: an n*m grid of students; each student picks arts or science.
 *   - cell (i,j) picking arts gains art[i][j], picking science gains sci[i][j];
 *   - if cell (i,j) picks arts and ALL its edge-adjacent cells pick arts,
 *     it additionally gains same_art[i][j];
 *   - if cell (i,j) picks science and ALL its edge-adjacent cells pick
 *     science, it additionally gains same_sci[i][j].
 * Maximize the total satisfaction.
 *
 * Min-cut model (source side = arts, sink side = science):
 *   cell node c:  s -> c with capacity art[c]   (cut if c is science)
 *                 c -> t with capacity sci[c]   (cut if c is arts)
 *   art bonus node A(c):  s -> A(c) with capacity same_art[c]
 *                 A(c) -> c and A(c) -> every neighbour, capacity INF.
 *        If any of those cells is on the science side, A(c) must also be on
 *        the science side (otherwise an INF edge is cut), so s -> A(c) is cut
 *        and the bonus is lost; if all are arts, A(c) can stay on the source
 *        side and the bonus is kept.
 *   science bonus node S(c):  c -> S(c) and every neighbour -> S(c), capacity
 *                 INF; S(c) -> t with capacity same_sci[c].
 *        If any of those cells is on the arts side, S(c) must also be on the
 *        arts side, so S(c) -> t is cut and the bonus is lost; if all are
 *        science, S(c) stays on the sink side and the bonus is kept.
 *   Let total = sum(art)+sum(sci)+sum(same_art)+sum(same_sci).  Every s-t cut
 *   removes exactly the satisfaction values that the corresponding assignment
 *   fails to earn, hence answer = total - min_cut = total - max_flow.
 *
 * Complexity: V = 3*n*m + 2 <= 30002, E <= 12*n*m edges (~1.2e5 add_edge
 * calls, ~2.4e5 arcs).  Forward paths are short (s -> bonus -> cell ->
 * bonus -> t), but residual level graphs can be deeper; the augmenting-path
 * search is therefore written iteratively with explicit stacks (no recursion
 * depth risk).  A full 100x100 random case runs in ~0.15 s / 7.4 MiB, and
 * the deepest level observed on 100x100 random data is 254.
 */

#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

static const int MAXV = 30005;
static const int INF = 1000000000;

struct Edge {
    int to;
    int cap;
    int rev;
};

static vector<Edge> g[MAXV];
static int level_[MAXV];
static int iter_[MAXV];
static int V, s, t;

static void add_edge(int u, int v, int c) {
    Edge a;
    a.to = v; a.cap = c; a.rev = (int)g[v].size();
    Edge b;
    b.to = u; b.cap = 0; b.rev = (int)g[u].size();
    g[u].push_back(a);
    g[v].push_back(b);
}

static void bfs() {
    for (int i = 0; i < V; ++i) level_[i] = -1;
    queue<int> q;
    level_[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = 0; i < (int)g[u].size(); ++i) {
            const Edge &e = g[u][i];
            if (e.cap > 0 && level_[e.to] < 0) {
                level_[e.to] = level_[u] + 1;
                q.push(e.to);
            }
        }
    }
}

static int dfs(int src, int dst, int limit) {
    /* Iterative augmenting-path search in the level graph.
       st_u[k] = node at depth k of the current path (st_u[0] = src);
       st_e[k] = index (in g[st_u[k-1]]) of the edge entering st_u[k]. */
    static int st_u[MAXV];
    static int st_e[MAXV];
    int top = 0;
    st_u[0] = src;
    for (;;) {
        int u = st_u[top];
        if (u == dst) {
            int f = limit;
            for (int k = 1; k <= top; ++k) {
                int p = st_u[k - 1];
                int cap = g[p][st_e[k]].cap;
                if (cap < f) f = cap;
            }
            for (int k = 1; k <= top; ++k) {
                int p = st_u[k - 1];
                Edge &e = g[p][st_e[k]];
                e.cap -= f;
                g[e.to][e.rev].cap += f;
            }
            return f;
        }
        int &i = iter_[u];
        while (i < (int)g[u].size()) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level_[e.to] == level_[u] + 1) break;
            ++i;
        }
        if (i == (int)g[u].size()) {
            if (top == 0) return 0;
            int p = st_u[top - 1];
            ++iter_[p];          /* the edge p -> u is dead in this phase */
            --top;
        } else {
            st_e[top + 1] = i;
            st_u[top + 1] = g[u][i].to;
            ++top;
        }
    }
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int N = n * m;
    vector<int> art(N), sci(N), same_art(N), same_sci(N);
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        if (scanf("%d", &art[i]) != 1) return 0;
        total += art[i];
    }
    for (int i = 0; i < N; ++i) {
        if (scanf("%d", &sci[i]) != 1) return 0;
        total += sci[i];
    }
    for (int i = 0; i < N; ++i) {
        if (scanf("%d", &same_art[i]) != 1) return 0;
        total += same_art[i];
    }
    for (int i = 0; i < N; ++i) {
        if (scanf("%d", &same_sci[i]) != 1) return 0;
        total += same_sci[i];
    }

    s = 3 * N;
    t = 3 * N + 1;
    V = 3 * N + 2;

    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int c = i * m + j;
            add_edge(s, c, art[c]);
            add_edge(c, t, sci[c]);

            int a = N + c;          /* arts bonus node */
            add_edge(s, a, same_art[c]);
            add_edge(a, c, INF);
            for (int k = 0; k < 4; ++k) {
                int ni = i + dr[k], nj = j + dc[k];
                if (ni >= 0 && ni < n && nj >= 0 && nj < m) {
                    add_edge(a, ni * m + nj, INF);
                }
            }

            int bnode = 2 * N + c;  /* science bonus node */
            add_edge(c, bnode, INF);
            for (int k = 0; k < 4; ++k) {
                int ni = i + dr[k], nj = j + dc[k];
                if (ni >= 0 && ni < n && nj >= 0 && nj < m) {
                    add_edge(ni * m + nj, bnode, INF);
                }
            }
            add_edge(bnode, t, same_sci[c]);
        }
    }

    long long flow = 0;
    for (;;) {
        bfs();
        if (level_[t] < 0) break;
        for (int i = 0; i < V; ++i) iter_[i] = 0;
        int f;
        while ((f = dfs(s, t, INF)) > 0) flow += f;
    }

    printf("%lld\n", total - flow);
    return 0;
}
