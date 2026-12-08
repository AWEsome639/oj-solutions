// LOJ 546  "Grid Graph"  (LibreOJ beta Round #7)
// ---------------------------------------------------------------------------
// 0. Model
// ---------------------------------------------------------------------------
// Travel along one straight line is free; the only cost is a quarter turn.
// Split the free cells into maximal horizontal runs and maximal vertical runs
// ("segments").  Then
//   * moving inside one segment costs 0 turns,
//   * every turn is exactly a switch  H-segment <-> V-segment  at a shared
//     cell, and such a switch always costs exactly 1 turn (left or right),
// so the answer for a target t is the shortest-path distance from the two
// segments containing s (both distance 0: the initial heading is free) in the
// bipartite graph  {H segments} -- {V segments}, edge = "share a cell", w = 1.
// Unreachable -> -1.  Every H<->V edge can really be walked with one turn,
// and any walk with T turns gives such a path of length T, so distances match.
//
// ---------------------------------------------------------------------------
// 1. Compression
// ---------------------------------------------------------------------------
// Only rows/columns that contain an obstacle or the start matter, and also the
// row just above / column just left of each of them (that row is the last row
// of the preceding "free block"), plus row n / column m.  Between two
// consecutive kept rows every row has the same obstacle pattern, so the
// smallest kept row >= r represents r; that representative is either r itself
// or an obstacle-free row with r, hence the segment ids are valid for r.
//   #kept rows, #kept cols  <= 2(k+1)+1
//   #segments <= (#obstacles + #kept rows) + (#obstacles + #kept cols) <= 3e5
//
// ---------------------------------------------------------------------------
// 2. Shortest paths without O(k^2) edges
// ---------------------------------------------------------------------------
// H segment (row i, columns [l,r]) touches every V segment covering a column
// of [l,r] at row i.  Sweep rows top-down and keep, for every column, the V
// segment that currently covers it; store this array in a persistent segment
// tree.  Version i = state after processing row i: columns blocked in row i
// hold the next V segment, but those columns never belong to an H segment of
// row i, and every other column holds the segment covering row i.  Visiting
// H(i,[l,r]) at distance d is then a range relaxation to distance d+1 on that
// version: a fully covered tree node enters the 0-1 BFS queue with weight 1,
// and a tree node passes distance 0 to its children, down to the leaves which
// store V-segment ids.  Symmetrically for V segments with a persistent tree
// over rows.  O((k log k) + q log k) time, O(k log k) memory.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <deque>
using namespace std;

static const int MAXK   = 50005;
static const int MAXC   = 100015;   // 2*(k+1)+1 kept coordinates
static const int MAXSEG = 320005;   // segment nodes
static const int MAXND  = 4300005;  // segment nodes + persistent tree nodes
static const int INF    = 0x3f3f3f3f;

static int N, M, K, Q;
static int xs, ys;

static int obx[MAXK], oby[MAXK];    // obstacle coordinates (input order)
static int ox[MAXK], oy[MAXK], ord[MAXK];

static int xd[MAXC], yd[MAXC], nx, ny;   // kept coordinate values

static vector<int> rObs[MAXC], rSeg[MAXC];   // per kept row: obstacle cols / segment id before each
static vector<int> cObs[MAXC], cSeg[MAXC];   // per kept col: obstacle rows / segment id before each

static int segTyp[MAXSEG], segLine[MAXSEG], segL[MAXSEG], segR[MAXSEG];
static int segCnt;

static int verRow[MAXK + 2], rtRow[MAXC], ptrRow[MAXC];
static int verCol[MAXK + 2], rtCol[MAXC], ptrCol[MAXC];

static int lc[MAXND], rc[MAXND];
static int tot;

static int dis[MAXND];
static char gone[MAXND];
static deque<int> dq;

static bool cmpOrd(int a, int b) {
    if (ox[a] != ox[b]) return ox[a] < ox[b];
    return oy[a] < oy[b];
}

// persistent segment tree over [1..n], leaves hold segment ids (0 = none)
static void build(int &rt, int l, int r, vector<int> *id) {
    if (l == r) { rt = id[l][0]; return; }
    rt = ++tot;
    int mid = (l + r) >> 1;
    build(lc[rt], l, mid, id);
    build(rc[rt], mid + 1, r, id);
}

static void upd(int &rt, int l, int r, int p, int v) {
    if (l == r) { rt = v; return; }
    ++tot; lc[tot] = lc[rt]; rc[tot] = rc[rt]; rt = tot;
    int mid = (l + r) >> 1;
    if (p <= mid) upd(lc[rt], l, mid, p, v);
    else          upd(rc[rt], mid + 1, r, p, v);
}

static void init(void) {
    scanf("%d %d %d %d", &N, &M, &K, &Q);
    int cx = 0, cy = 0;
    for (int i = 1; i <= K; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        obx[i] = x; oby[i] = y;
        xd[++cx] = x; if (x > 1) xd[++cx] = x - 1;
        yd[++cy] = y; if (y > 1) yd[++cy] = y - 1;
    }
    scanf("%d %d", &xs, &ys);
    xd[++cx] = xs; if (xs > 1) xd[++cx] = xs - 1;
    yd[++cy] = ys; if (ys > 1) yd[++cy] = ys - 1;
    xd[++cx] = N; yd[++cy] = M;
    sort(xd + 1, xd + cx + 1);
    nx = (int)(unique(xd + 1, xd + cx + 1) - xd - 1);
    sort(yd + 1, yd + cy + 1);
    ny = (int)(unique(yd + 1, yd + cy + 1) - yd - 1);

    for (int i = 1; i <= K; i++) {
        ox[i] = (int)(lower_bound(xd + 1, xd + nx + 1, obx[i]) - xd);
        oy[i] = (int)(lower_bound(yd + 1, yd + ny + 1, oby[i]) - yd);
        ord[i] = i;
    }
    sort(ord + 1, ord + K + 1, cmpOrd);

    // one H segment and one V segment ending right before each obstacle
    for (int t = 1; t <= K; t++) {
        int i = ord[t], x = ox[i], y = oy[i];
        int p = rObs[x].empty() ? 0 : rObs[x].back();
        if (y - p >= 2) {
            ++segCnt; segTyp[segCnt] = 1; segLine[segCnt] = x;
            segL[segCnt] = p + 1; segR[segCnt] = y - 1;
            rSeg[x].push_back(segCnt);
        } else rSeg[x].push_back(0);
        p = cObs[y].empty() ? 0 : cObs[y].back();
        if (x - p >= 2) {
            ++segCnt; segTyp[segCnt] = 2; segLine[segCnt] = y;
            segL[segCnt] = p + 1; segR[segCnt] = x - 1;
            cSeg[y].push_back(segCnt);
        } else cSeg[y].push_back(0);
        rObs[x].push_back(y);
        cObs[y].push_back(x);
    }
    // tail run of every kept row / column (also for rows/cols without obstacles)
    for (int i = 1; i <= nx; i++) {
        int p = rObs[i].empty() ? 0 : rObs[i].back();
        if (p < ny) {
            ++segCnt; segTyp[segCnt] = 1; segLine[segCnt] = i;
            segL[segCnt] = p + 1; segR[segCnt] = ny;
            rSeg[i].push_back(segCnt);
        } else rSeg[i].push_back(0);
        rObs[i].push_back(ny + 1);          // sentinel for lower_bound
    }
    for (int j = 1; j <= ny; j++) {
        int p = cObs[j].empty() ? 0 : cObs[j].back();
        if (p < nx) {
            ++segCnt; segTyp[segCnt] = 2; segLine[segCnt] = j;
            segL[segCnt] = p + 1; segR[segCnt] = nx;
            cSeg[j].push_back(segCnt);
        } else cSeg[j].push_back(0);
        cObs[j].push_back(nx + 1);
    }
}

static void link(void) {
    tot = segCnt;

    // versions over columns: active V segment of each column, row by row
    build(verRow[0], 1, ny, cSeg);
    int cur = 0;
    memset(ptrRow, 0, sizeof(ptrRow));
    for (int i = 1; i <= nx; i++) {
        for (size_t t = 0; t < rObs[i].size(); t++) {
            int v = rObs[i][t];
            if (v > ny) break;
            ++ptrRow[v];
            int id = cSeg[v][ptrRow[v]];
            if (id) {
                verRow[cur + 1] = verRow[cur];
                upd(verRow[cur + 1], 1, ny, v, id);
                ++cur;
            }
        }
        rtRow[i] = verRow[cur];
    }

    // versions over rows: active H segment of each row, column by column
    build(verCol[0], 1, nx, rSeg);
    cur = 0;
    memset(ptrCol, 0, sizeof(ptrCol));
    for (int j = 1; j <= ny; j++) {
        for (size_t t = 0; t < cObs[j].size(); t++) {
            int v = cObs[j][t];
            if (v > nx) break;
            ++ptrCol[v];
            int id = rSeg[v][ptrCol[v]];
            if (id) {
                verCol[cur + 1] = verCol[cur];
                upd(verCol[cur + 1], 1, nx, v, id);
                ++cur;
            }
        }
        rtCol[j] = verCol[cur];
    }
}

// range relaxation: every segment stored in rt's [a,b] may be reached at x+1
static void relax(int rt, int l, int r, int a, int b, int x) {
    if (!rt || b < l || r < a) return;
    if (a <= l && r <= b) {
        if (dis[rt] > x + 1) { dis[rt] = x + 1; dq.push_back(rt); }
        return;
    }
    int mid = (l + r) >> 1;
    relax(lc[rt], l, mid, a, b, x);
    relax(rc[rt], mid + 1, r, a, b, x);
}

static int segH(int i, int j) {
    int p = (int)(lower_bound(rObs[i].begin(), rObs[i].end(), j) - rObs[i].begin());
    return rSeg[i][p];
}
static int segV(int i, int j) {
    int p = (int)(lower_bound(cObs[j].begin(), cObs[j].end(), i) - cObs[j].begin());
    return cSeg[j][p];
}

static void bfs(void) {
    memset(dis, 0x3f, sizeof(int) * (size_t)(tot + 1));
    memset(gone, 0, (size_t)(tot + 1));
    int sxi = (int)(lower_bound(xd + 1, xd + nx + 1, xs) - xd);
    int syi = (int)(lower_bound(yd + 1, yd + ny + 1, ys) - yd);
    int h0 = segH(sxi, syi), v0 = segV(sxi, syi);
    dis[h0] = 0; dis[v0] = 0;
    dq.push_back(h0); dq.push_back(v0);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        if (gone[u]) continue;
        gone[u] = 1;
        int d = dis[u];
        if (u <= segCnt) {
            if (segTyp[u] == 1) relax(rtRow[segLine[u]], 1, ny, segL[u], segR[u], d);
            else                relax(rtCol[segLine[u]], 1, nx, segL[u], segR[u], d);
        } else {
            if (lc[u] && dis[lc[u]] > d) { dis[lc[u]] = d; dq.push_front(lc[u]); }
            if (rc[u] && dis[rc[u]] > d) { dis[rc[u]] = d; dq.push_front(rc[u]); }
        }
    }
}

int main(void) {
    init();
    link();
    bfs();
    for (int t = 0; t < Q; t++) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) break;
        int i = (int)(lower_bound(xd + 1, xd + nx + 1, x) - xd);
        int j = (int)(lower_bound(yd + 1, yd + ny + 1, y) - yd);
        int a = dis[segH(i, j)], b = dis[segV(i, j)];
        int r = a < b ? a : b;
        if (r >= INF) printf("-1\n");
        else printf("%d\n", r);
    }
    return 0;
}
