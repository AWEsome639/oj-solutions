// Luogu P2611 [ZJOI2012] Xiao Lan's Friend
//
// Count subrectangles of an R x C grid that contain at least one marked cell.
// Complement: answer = total - empty, where empty = subrectangles with no mark.
//
// Sweep rows top to bottom.  For every column keep h[c] = number of consecutive
// empty rows ending at the current row.  The number of empty rectangles whose
// bottom row is the current row equals the sum of min(h[l..r]) over all column
// intervals [l, r].
//
// The h array is maintained as a min-Cartesian tree over columns (implicit
// treap keyed by column index, heap ordered by (h, fixed random rank)).  Node v
// contributes h[v] * (size(left)+1) * (size(right)+1) to the sum of subarray
// minima; agg[v] is that total over v's subtree, so the answer for the current
// bottom row is agg[root] + row * C*(C+1)/2, because every height is
// h[c] = stored[c] + row for a fixed stored value between resets.  A mark at
// column y resets h[y] to 0, i.e. stored[y] = -row, done with split/merge.
//
// Expected complexity O(C + N log C + R) under the problem's guarantee that the
// marked cells are generated uniformly at random (Cartesian tree height is
// expected O(log C)); memory O(C + N).

#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXC = 40005;
static const int MAXN = 100005;

struct Point {
    int x;
    int y;
};

static Point pts[MAXN];
static int R, C, N;

struct Node {
    int ch[2];
    int val;                  // stored height (actual height - current row)
    unsigned long long rk;    // fixed random tie-break rank
    int sz;
    long long agg;            // sum of subarray minima of stored values
};

static Node tr[MAXC];
static int root;
static long long subCnt;      // C*(C+1)/2, number of column intervals

static inline unsigned long long mix64(unsigned long long x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline void pull(int x) {
    int l = tr[x].ch[0];
    int r = tr[x].ch[1];
    tr[x].sz = tr[l].sz + tr[r].sz + 1;
    tr[x].agg = tr[l].agg + tr[r].agg
              + (long long)tr[x].val * (long long)(tr[l].sz + 1) * (long long)(tr[r].sz + 1);
}

// Split into a = first k columns, b = the rest.
static void split(int x, int k, int &a, int &b) {
    if (x == 0) {
        a = 0;
        b = 0;
        return;
    }
    int l = tr[x].ch[0];
    if (tr[l].sz >= k) {
        split(l, k, a, tr[x].ch[0]);
        b = x;
        pull(b);
    } else {
        split(tr[x].ch[1], k - tr[l].sz - 1, tr[x].ch[1], b);
        a = x;
        pull(a);
    }
}

// Merge two adjacent column ranges; the smaller (val, rk) becomes the root.
static int merge(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    if (tr[a].val < tr[b].val || (tr[a].val == tr[b].val && tr[a].rk < tr[b].rk)) {
        tr[a].ch[1] = merge(tr[a].ch[1], b);
        pull(a);
        return a;
    } else {
        tr[b].ch[0] = merge(a, tr[b].ch[0]);
        pull(b);
        return b;
    }
}

static void buildTree(void) {
    for (int c = 1; c <= C; ++c) {
        tr[c].ch[0] = 0;
        tr[c].ch[1] = 0;
        tr[c].val = 0;
        tr[c].rk = mix64((unsigned long long)c);
        tr[c].sz = 1;
        tr[c].agg = 0;
    }
    root = 0;
    for (int c = 1; c <= C; ++c) root = merge(root, c);
}

// Set column y to height 0 at the given (1-based) row.
static void resetColumn(int y, int row) {
    int a, b, mid;
    split(root, y - 1, a, b);
    split(b, 1, mid, b);
    tr[mid].ch[0] = 0;
    tr[mid].ch[1] = 0;
    tr[mid].val = -row;
    tr[mid].sz = 1;
    tr[mid].agg = (long long)tr[mid].val;   // single node: agg = val * 1 * 1
    root = merge(merge(a, mid), b);
}

static bool pointLess(const Point &p, const Point &q) {
    if (p.x != q.x) return p.x < q.x;
    return p.y < q.y;
}

int main(void) {
    if (scanf("%d %d %d", &R, &C, &N) != 3) return 0;
    for (int i = 0; i < N; ++i) {
        if (scanf("%d %d", &pts[i].x, &pts[i].y) != 2) return 0;
    }
    sort(pts, pts + N, pointLess);

    subCnt = (long long)C * (long long)(C + 1) / 2;
    long long total = ((long long)R * (long long)(R + 1) / 2) * subCnt;

    buildTree();

    long long emptySum = 0;
    int p = 0;
    for (int row = 1; row <= R; ++row) {
        while (p < N && pts[p].x == row) {
            resetColumn(pts[p].y, row);
            ++p;
        }
        emptySum += tr[root].agg + (long long)row * subCnt;
    }

    printf("%lld\n", total - emptySum);
    return 0;
}
