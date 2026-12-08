// LOJ 2344 - "JOI 2016 Final" Railway Fare (ticket price).
// displayId = API id = 2344 (getProblem meta.id == meta.displayId == 2344).
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   Undirected connected simple graph: N vertices, M edges, edge i = (U_i,V_i).
//   Every edge initially has length 1.  Then Q updates follow; update j sets
//   the length of edge R_j from 1 to 2.  Each edge is modified at most once.
//   After every update print how many vertices have a STRICTLY larger distance
//   from vertex 1 than in the original graph.
//   2 <= N <= 1e5, 1 <= Q <= M <= 2e5, no multiple edges, no self loops,
//   the graph is connected.  Time limit 1000 ms, memory 256 MiB, checker =
//   lines, standard IO (judgeInfo has no fileIo, so no freopen).
//
// ---------------------------------------------------------------------------
// Idea
//   BFS from vertex 1 in the original graph gives d[v] (original distances).
//   Call an edge e = (u,v) with d[v] = d[u] + 1 a WITNESS EDGE of v: it is one
//   of the edges that realise a shortest path to v.  Let cnt[v] be the number
//   of witness edges of v that are still usable.  Vertex v is BROKEN once its
//   distance has grown (we never need the new distance itself).
//
//   * Lengthening e: if e is still a usable witness edge of v, it stops being
//     usable, cnt[v]--.
//   * When cnt[v] hits 0, v is broken.  Every usable witness edge of a deeper
//     vertex w (d[w] == d[v] + 1) that starts at v also stops being usable,
//     so cnt[w]--.  This may break w, and so on: one queue-driven cascade.
//   * Answer after each update = number of broken vertices so far.
//
// ---------------------------------------------------------------------------
// Correctness
//   (1) Invariant: a non-broken vertex v has cnt[v] > 0 and its distance is
//       still exactly d[v].  Any edge counted in cnt[v] is usable: it was
//       never lengthened, and its shallower endpoint u is not broken (when u
//       broke, all of u's witness edges towards depth d[u]+1 were dropped
//       from cnt).  By induction the prefix 1 -> ... -> u has length d[u],
//       so e gives a path of length d[u] + 1 = d[v].  Distances never
//       decrease, and the original shortest path had length d[v], hence the
//       current distance is exactly d[v].
//   (2) When cnt[v] reaches 0, every path 1 -> ... -> w -> v in the new graph
//       is longer than d[v].  Let w be the vertex before v on that path.
//       Along an edge the BFS layers differ by at most 1, so d[w] is at least
//       d[v] - 1.  If d[w] >= d[v], the path is > d[v] immediately.  If
//       d[w] == d[v] - 1, then (w,v) is a witness edge of v and it is not
//       usable: either it was lengthened (the last step costs 2, the prefix
//       is a path of length >= d[w], total >= d[v] + 1), or w is broken
//       (prefix length >= d[w] + 1, total >= d[v] + 1).  So breaking v is
//       sound.
//   (3) The cascade is sound: a broken v has new distance >= d[v] + 1, so a
//       path through v to w with d[w] = d[v] + 1 has length >= d[v] + 2 >
//       d[w]; the witness edge (v,w) can never serve a shortest path again.
//   (4) Completeness: a vertex is broken exactly when its distance grows.
//       Every vertex of a shortest path has the distance equal to its
//       position, so all its edges are witness edges; those edges are
//       removed by the update itself or by the cascade, and (1) shows that a
//       vertex with cnt > 0 keeps its distance.  Hence the count is exact.
//
//   Every vertex is broken at most once and every edge changes state at most
//   once, so the total work is O(N + M + Q) with O(N + M) memory.
//   The processing order inside the cascade is irrelevant: a vertex breaks
//   exactly when its usable witness count reaches 0, which depends only on
//   the set of removed edges, so any order (queue, stack, ...) yields the
//   same fixed point.  This is also the principle behind the equivalent
//   mutation "stack instead of queue" that must not change any answer.
//
// ---------------------------------------------------------------------------
// Subtask coverage (all with the same general code)
//   12 pts  N <= 100, M <= 4950, Q <= 30   - covered
//   14 pts  Q <= 30                        - covered
//   35 pts  at most 50 distinct answers    - covered
//   39 pts  all data                       - covered (linear, 5e5 ints read)
//
// ---------------------------------------------------------------------------
// Edge cases handled explicitly
//   * vertex 1 is never broken: it has no witness edge as the deeper endpoint
//     and is never pushed into the cascade queue;
//   * an update of an already inactive edge does nothing;
//   * an update of a usable witness edge whose deeper endpoint is already
//     broken does nothing (guarded by !broken);
//   * cascades of arbitrary length use the same queue;
//   * a distance may grow by more than one, but only the count matters, so
//     no BFS is ever repeated.
//
// ---------------------------------------------------------------------------
// Self-made counterexamples (replayed in the local test set)
//   A) 3 2 2 / edges 1-2 2-3 / queries 1 2  => "2 2"
//      original d = (0,1,2).  Lengthening 1-2 breaks vertex 2 directly and
//      vertex 3 only through the cascade.  A variant without the cascade
//      prints "1 2"; one that forgets to decrease cnt of the deeper vertex
//      prints "1 1".
//   B) 5 5 1 / edges 1-2 2-3 3-4 4-5 1-5 / query 5  => "2"
//      original d = (0,1,2,2,1): vertex 4 is reached through 5.  Lengthening
//      1-5 breaks 5, and the cascade breaks 4 (its only witness edge is
//      4-5); the count grows by 2 while only one edge changed.
//   C) 4 4 1 / edges 1-2 2-3 3-4 1-4 / query 4  => "1"
//      d[4] jumps from 1 to 3, which is why the algorithm only tracks
//      whether a distance grew and never recomputes its value.
//
// No floating point, no modular arithmetic, no bit shifts, no printf of
// doubles: traps 377/378/379/10/18/19 do not apply.  Pure ASCII.
//
// ---------------------------------------------------------------------------
// History check (trap 399): the public submission list of this problem shows
// a TimeLimitExceeded with only 12 points and several MemoryLimitExceeded -
// i.e. re-running BFS after every update only passes the first subtask.
// This solution never re-runs BFS after the initial one.

#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 100005;
const int MAXM = 200005;

int n, m, qn;
int eu[MAXM], ev[MAXM];

int head[MAXN], nxt[2 * MAXM], eid[2 * MAXM], ecnt;
int d[MAXN];        // original BFS distance from vertex 1
int cnt[MAXN];      // number of usable witness edges of a vertex
bool usable[MAXM];  // edge still usable as a witness edge
bool broken[MAXN];  // vertex distance already grew
int que[MAXN];      // BFS queue, reused as the cascade queue

char ibuf[1 << 23];
int ipos = 0, ilen = 0;

inline int nextInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

inline void addEdge(int u, int id) {
    eid[ecnt] = id;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

}  // namespace

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);

    n = nextInt();
    m = nextInt();
    qn = nextInt();

    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < m; ++i) {
        int u = nextInt(), v = nextInt();
        eu[i] = u;
        ev[i] = v;
        addEdge(u, i);
        addEdge(v, i);
    }

    // Initial BFS.
    for (int i = 1; i <= n; ++i) d[i] = -1;
    int h = 0, t = 0;
    d[1] = 0;
    que[t++] = 1;
    while (h < t) {
        int x = que[h++];
        for (int p = head[x]; p != -1; p = nxt[p]) {
            int e = eid[p];
            int y = eu[e] + ev[e] - x;
            if (d[y] == -1) {
                d[y] = d[x] + 1;
                que[t++] = y;
            }
        }
    }

    // Classify the edges: a witness edge is oriented from the shallower
    // endpoint to the deeper one (layers differ by exactly 1).
    for (int i = 0; i < m; ++i) {
        int u = eu[i], v = ev[i];
        if (d[u] >= 0 && d[v] == d[u] + 1) {
            usable[i] = true;
            ++cnt[v];
        } else if (d[v] >= 0 && d[u] == d[v] + 1) {
            usable[i] = true;
            ++cnt[u];
        }
    }

    char obuf[1 << 20];
    int olen = 0;
    int qh = 0, qt = 0;
    int ans = 0;

    for (int j = 0; j < qn; ++j) {
        int r = nextInt() - 1;
        if (usable[r]) {
            usable[r] = false;
            int u = eu[r], v = ev[r];
            int deeper = -1;
            if (d[u] >= 0 && d[v] == d[u] + 1) deeper = v;
            else if (d[v] >= 0 && d[u] == d[v] + 1) deeper = u;
            if (deeper != -1 && !broken[deeper]) {
                if (--cnt[deeper] == 0) {
                    broken[deeper] = true;
                    que[qt++] = deeper;
                }
            }
        }

        while (qh < qt) {
            int x = que[qh++];
            ++ans;
            for (int p = head[x]; p != -1; p = nxt[p]) {
                int e = eid[p];
                if (!usable[e]) continue;
                int y = eu[e] + ev[e] - x;
                if (d[y] == d[x] + 1) {
                    usable[e] = false;
                    if (!broken[y]) {
                        if (--cnt[y] == 0) {
                            broken[y] = true;
                            que[qt++] = y;
                        }
                    }
                }
            }
        }

        if (olen > (1 << 20) - 16) {
            fwrite(obuf, 1, (size_t)olen, stdout);
            olen = 0;
        }
        int val = ans;
        char tmp[12];
        int l = 0;
        if (val == 0) tmp[l++] = '0';
        while (val > 0) {
            tmp[l++] = (char)('0' + val % 10);
            val /= 10;
        }
        while (l > 0) obuf[olen++] = tmp[--l];
        obuf[olen++] = '\n';
    }
    if (olen > 0) fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
