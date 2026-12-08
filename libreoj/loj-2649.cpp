/*
 * LOJ #2649 "POI 2007 Stage 1 / Offices (Biura)"
 * ------------------------------------------------------------------
 * Restated problem.  There are n employees and m pairs of employees
 * that know each other (unknown pairs are "strangers").  Split the
 * employees into as many offices as possible so that any two
 * employees that sit in DIFFERENT offices know each other.  Output
 * the maximum number of offices, then the office sizes in
 * non-decreasing order (any optimal assignment; the sorted size
 * list is in fact unique, see below).
 *
 * Reduction to connected components of the complement graph.
 *
 * Let G be the "knows" graph (edges = the m given pairs) and let H
 * be its complement on the same vertex set (edge u-v iff u and v do
 * NOT know each other; no self loops).
 *
 * Lemma 1.  If u and v are not adjacent in G, they must share an
 * office.
 *   Proof: if they were in different offices the requirement "any
 *   two employees in different offices know each other" would be
 *   violated for the pair (u,v).
 *
 * Lemma 2.  Every connected component of H lies inside one office.
 *   Proof: by Lemma 1 each H-edge has both endpoints in one office;
 *   along an H-path this forces every consecutive pair, hence the
 *   whole component, into the same office (equality of offices is
 *   transitive).
 *
 * Lemma 3.  Putting every connected component of H into its own
 * office is a valid assignment.
 *   Proof: take u,v in different H-components.  If u and v did not
 *   know each other, the edge u-v would belong to H and join their
 *   components, contradiction.  So every cross-component pair is a
 *   G-edge and the requirement holds.
 *
 * Theorem.  The maximum number of offices equals the number of
 * connected components of H, and the multiset of office sizes is
 * exactly the multiset of H-component sizes.
 *   Proof: by Lemma 2 every office is a union of H-components, so
 *   #offices <= #components; Lemma 3 attains equality.  Since an
 *   optimal solution has #offices = #components and every office is
 *   a non-empty union of components, each office is exactly one
 *   component.  Hence the sorted size list is unique, which is why
 *   the "lines" checker can accept the answer even though the
 *   statement says any assignment is allowed.
 *
 * Algorithm (complement-graph BFS in O(n + m)).
 *
 * Keep the set U of not-yet-visited vertices as a doubly linked list.
 * Repeatedly:
 *   - take the head r of U as a new BFS root, detach it, size = 1;
 *   - pop u from the queue, mark every G-neighbour of u with a fresh
 *     stamp;
 *   - walk the linked list U: a vertex w with mark[w] != stamp is NOT
 *     a G-neighbour of u, i.e. w is an H-neighbour of u, so detach w,
 *     enqueue it and increase the component size; a marked w stays;
 *   - when the queue empties, the current component is complete.
 * The graph is undirected, so one marking pass per popped vertex is
 * enough.
 *
 * Complexity proof.  Marking costs sum(deg(u)) = 2m.  A scan step at
 * vertex u either removes w from U (every vertex is removed once in
 * total) or finds w to be a G-neighbour of u; the pair (u,w) is then
 * a distinct edge of G, and an edge is charged at most once because
 * u is already removed from U when it is processed.  So all scans
 * together cost O(n + m).  Overall time O(n + m), memory O(n + m):
 * the arrays below need about 34 MB, inside the 64 MB limit.
 *
 * Implementation notes.
 *   - 0-based vertices inside the program, 1-based in the input.
 *   - Forward-star adjacency: 2m directed arcs.
 *   - "mark[w] == stamp" means "w is adjacent to the current u in G".
 *   - No clamping, no floating point, no shifts with large counts.
 */

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100000 + 5;
static const int MAXM = 2000000 + 5;

static int head[MAXN];
static int arcTo[2 * MAXM];
static int arcNxt[2 * MAXM];
static int arcCnt;

static int markArr[MAXN];
static int stampCur;

static int listPrv[MAXN], listNxt[MAXN];
static int queArr[MAXN];
static int compSize[MAXN];

static char inBuf[1 << 20];
static int inPos = 0, inLen = 0;

static inline int getCharFast(void) {
    if (inPos == inLen) {
        inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return (unsigned char)inBuf[inPos++];
}

static inline int readInt(void) {
    int c = getCharFast();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c < 0) return 0;
        c = getCharFast();
    }
    int sign = 1;
    if (c == '-') { sign = -1; c = getCharFast(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getCharFast();
    }
    return sign * x;
}

static char outBuf[1 << 20];
static int outPos = 0;

static inline void flushOut(void) {
    if (outPos > 0) {
        fwrite(outBuf, 1, (size_t)outPos, stdout);
        outPos = 0;
    }
}

static inline void putCharFast(char ch) {
    if (outPos >= (int)sizeof(outBuf) - 2) flushOut();
    outBuf[outPos++] = ch;
}

static inline void putIntFast(int x) {
    char tmp[16];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    while (x > 0) { tmp[len++] = (char)('0' + x % 10); x /= 10; }
    while (len > 0) putCharFast(tmp[--len]);
}

int main(void) {
    int n = readInt();
    int m = readInt();
    if (n <= 0) { flushOut(); return 0; }

    for (int i = 0; i < n; ++i) head[i] = -1;
    arcCnt = 0;
    for (int i = 0; i < m; ++i) {
        int a = readInt() - 1;
        int b = readInt() - 1;
        arcTo[arcCnt] = b;
        arcNxt[arcCnt] = head[a];
        head[a] = arcCnt++;
        arcTo[arcCnt] = a;
        arcNxt[arcCnt] = head[b];
        head[b] = arcCnt++;
    }

    /* Build the doubly linked list of unvisited vertices 0..n-1. */
    for (int i = 0; i < n; ++i) {
        listPrv[i] = (i > 0) ? i - 1 : -1;
        listNxt[i] = (i + 1 < n) ? i + 1 : -1;
    }
    for (int i = 0; i <= n; ++i) markArr[i] = 0;
    stampCur = 0;

    int first = 0;
    int compCnt = 0;

    while (first != -1) {
        /* Detach the root of the next component. */
        int root = first;
        first = listNxt[root];
        if (first != -1) listPrv[first] = -1;

        int qh = 0, qt = 0;
        queArr[qt++] = root;
        int size = 1;

        while (qh < qt) {
            int u = queArr[qh++];
            ++stampCur;
            int st = stampCur;
            for (int e = head[u]; e != -1; e = arcNxt[e])
                markArr[arcTo[e]] = st;

            int w = first;
            while (w != -1) {
                int nextW = listNxt[w];
                if (markArr[w] != st) {
                    /* w is not a G-neighbour of u: H-edge u-w. */
                    if (listPrv[w] != -1) listNxt[listPrv[w]] = nextW;
                    else first = nextW;
                    if (nextW != -1) listPrv[nextW] = listPrv[w];
                    queArr[qt++] = w;
                    ++size;
                }
                w = nextW;
            }
        }

        compSize[compCnt++] = size;
    }

    sort(compSize, compSize + compCnt);

    putIntFast(compCnt);
    putCharFast('\n');
    for (int i = 0; i < compCnt; ++i) {
        if (i > 0) putCharFast(' ');
        putIntFast(compSize[i]);
    }
    putCharFast('\n');
    flushOut();
    return 0;
}
