// LibreOJ 2986  "SHOI2008" Traffic Jam  (Open / Close / Ask on a 2 x C grid)
//
// Model.  Vertices are (row, col) with row in {1,2}, col in [1,C].  Edges are
//   * vertical   (1,c)-(2,c)      for every column c,
//   * horizontal (r,c)-(r,c+1)    for every row r and gap c.
// At the beginning every edge is blocked.  Each query line is one of
//   Open  r1 c1 r2 c2 : the road between two adjacent cities becomes usable,
//   Close r1 c1 r2 c2 : that road becomes blocked,
//   Ask   r1 c1 r2 c2 : are the two cities connected right now?
// and a single line "Exit" terminates the input.  C <= 1e5, lines <= 1e5.
//
// Segment tree over the columns.  For a column interval [l,r] keep the
// connectivity relation of its four corner cities, using only edges whose two
// endpoints lie inside the interval:
//   TL=(1,l)  TR=(1,r)  BL=(2,l)  BR=(2,r)
// as six flags
//   tltr = TL-TR,  blbr = BL-BR,  tlbl = TL-BL,
//   trbr = TR-BR,  tlbr = TL-BR,  bltr = BL-TR.
// These six flags are exactly the pairwise connectivity of the four corners,
// so they are a complete summary of the interval as seen from outside.
//
// Merging A=[l,m] and B=[m+1,r] therefore only needs a union-find on the eight
// corners of A and B plus the two horizontal edges at the gap m: first close
// each side under its own six flags, then add htop[m] (TR_A-TL_B) and
// hbot[m] (BR_A-BL_B), then read the six combined flags off the union-find.
// Because the summary of each side is a genuine equivalence relation, the DSU
// also captures paths that cross the gap several times (e.g. top to the right,
// back on the bottom, then top again), so pull() is exact.
//
// A leaf (a single column c) has TL = TR = (1,c) and BL = BR = (2,c), hence
// tltr = blbr = 1 and every other flag equals "vertical edge in column c".
//
// A query (r1,c1)-(r2,c2), assume c1 <= c2.  A path may also spend time in the
// columns left of c1 or right of c2.  Such a detour is attached to the rest of
// the graph only at column c1 (respectively c2), so its entire effect on the
// answer is whether it joins the two cities of that column:
//   * the piece [1,c1]  contributes "TL-BL connected"  (its trbr flag),
//   * the piece [c2,C]  contributes "TR-BR connected"  (its tlbl flag).
// Hence the answer is the connectivity of (r1,c1) and (r2,c2) in the union of
//   the six flags of [c1,c2],  (TL,BL) if trbr of [1,c1],
//                             (TR,BR) if tlbl of [c2,C],
// which is again one small union-find query.  This is O(log C) per line.
//
// Complexity: O(C) build, O(log C) per operation, O(C) memory.

#include <cstdio>
#include <cstring>

static const int MAXC = 100005;

struct Node {
    unsigned char tltr, blbr, tlbl, trbr, tlbr, bltr;
};

static int C;
static Node seg[4 * MAXC];
static unsigned char vert[MAXC];          // vertical edge inside column c
static unsigned char htop[MAXC], hbot[MAXC];  // horizontal edge at gap c

// Union-find on at most eight nodes, used by both mergeNode and askConn.
static int par[8];

static inline int findroot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static inline void unite(int a, int b) {
    a = findroot(a);
    b = findroot(b);
    if (a != b) par[a] = b;
}

static inline Node makeLeaf(int c) {
    Node t;
    unsigned char v = vert[c];
    t.tltr = 1;   // TL and TR are the same city
    t.blbr = 1;   // BL and BR are the same city
    t.tlbl = v;
    t.trbr = v;
    t.tlbr = v;
    t.bltr = v;
    return t;
}

// A = [l,m], B = [m+1,r], gap = m.
static inline Node mergeNode(const Node &A, const Node &B, int gap) {
    for (int i = 0; i < 8; i++) par[i] = i;
    // corners of A: 0 TL, 1 TR, 2 BL, 3 BR
    if (A.tltr) unite(0, 1);
    if (A.blbr) unite(2, 3);
    if (A.tlbl) unite(0, 2);
    if (A.trbr) unite(1, 3);
    if (A.tlbr) unite(0, 3);
    if (A.bltr) unite(2, 1);
    // corners of B: 4 TL, 5 TR, 6 BL, 7 BR
    if (B.tltr) unite(4, 5);
    if (B.blbr) unite(6, 7);
    if (B.tlbl) unite(4, 6);
    if (B.trbr) unite(5, 7);
    if (B.tlbr) unite(4, 7);
    if (B.bltr) unite(6, 5);
    // the two roads crossing the gap
    if (htop[gap]) unite(1, 4);
    if (hbot[gap]) unite(3, 6);
    Node t;
    t.tltr = (unsigned char)(findroot(0) == findroot(5));
    t.blbr = (unsigned char)(findroot(2) == findroot(7));
    t.tlbl = (unsigned char)(findroot(0) == findroot(2));
    t.trbr = (unsigned char)(findroot(5) == findroot(7));
    t.tlbr = (unsigned char)(findroot(0) == findroot(7));
    t.bltr = (unsigned char)(findroot(2) == findroot(5));
    return t;
}

static void build(int node, int l, int r) {
    if (l == r) {
        seg[node] = makeLeaf(l);
        return;
    }
    int m = (l + r) >> 1;
    build(node << 1, l, m);
    build(node << 1 | 1, m + 1, r);
    seg[node] = mergeNode(seg[node << 1], seg[node << 1 | 1], m);
}

static void updateVert(int node, int l, int r, int c) {
    if (l == r) {
        seg[node] = makeLeaf(l);
        return;
    }
    int m = (l + r) >> 1;
    if (c <= m) updateVert(node << 1, l, m, c);
    else updateVert(node << 1 | 1, m + 1, r, c);
    seg[node] = mergeNode(seg[node << 1], seg[node << 1 | 1], m);
}

// The horizontal edge at gap c belongs to the unique node whose split is c.
static void updateGap(int node, int l, int r, int c) {
    if (l == r) return;          // a single column has no gap inside it
    int m = (l + r) >> 1;
    if (c < m) updateGap(node << 1, l, m, c);
    else if (c > m) updateGap(node << 1 | 1, m + 1, r, c);
    seg[node] = mergeNode(seg[node << 1], seg[node << 1 | 1], m);
}

// Range query: collect the O(log C) canonical pieces left to right.
static Node qbuf[128];
static int qr_[128];
static int qn;

static void collect(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qbuf[qn] = seg[node];
        qr_[qn] = r;
        qn++;
        return;
    }
    int m = (l + r) >> 1;
    if (ql <= m) collect(node << 1, l, m, ql, qr);
    if (qr > m) collect(node << 1 | 1, m + 1, r, ql, qr);
}

static Node queryRange(int l, int r) {
    qn = 0;
    collect(1, 1, C, l, r);
    Node cur = qbuf[0];
    for (int i = 1; i < qn; i++) cur = mergeNode(cur, qbuf[i], qr_[i - 1]);
    return cur;
}

static bool askConn(int r1, int c1, int r2, int c2) {
    if (c1 > c2) {
        int t = c1; c1 = c2; c2 = t;
        t = r1; r1 = r2; r2 = t;
    }
    if (c1 == c2 && r1 == r2) return true;
    Node mid = queryRange(c1, c2);
    // The detour pieces must be queried before the union-find below is built:
    // queryRange -> mergeNode reuses par[], so it would overwrite the unions.
    bool leftJoin = false, rightJoin = false;
    // left detour: [1,c1] joins the two cities of column c1 iff its trbr holds
    if (c1 > 1) {
        Node p = queryRange(1, c1);
        leftJoin = p.trbr != 0;
    }
    // right detour: [c2,C] joins the two cities of column c2 iff its tlbl holds
    if (c2 < C) {
        Node q = queryRange(c2, C);
        rightJoin = q.tlbl != 0;
    }
    for (int i = 0; i < 4; i++) par[i] = i;
    // 0 TL=(1,c1), 1 TR=(1,c2), 2 BL=(2,c1), 3 BR=(2,c2)
    if (mid.tltr) unite(0, 1);
    if (mid.blbr) unite(2, 3);
    if (mid.tlbl) unite(0, 2);
    if (mid.trbr) unite(1, 3);
    if (mid.tlbr) unite(0, 3);
    if (mid.bltr) unite(2, 1);
    if (leftJoin) unite(0, 2);
    if (rightJoin) unite(1, 3);
    int s = (r1 == 1) ? 0 : 2;
    int t = (r2 == 1) ? 1 : 3;
    return findroot(s) == findroot(t);
}

int main(void) {
    if (scanf("%d", &C) != 1) return 0;
    for (int c = 1; c <= C; c++) vert[c] = 0;
    for (int c = 1; c < C; c++) { htop[c] = 0; hbot[c] = 0; }
    build(1, 1, C);

    char op[16];
    while (scanf("%15s", op) == 1) {
        if (op[0] == 'E') break;   // "Exit"
        int r1, c1, r2, c2;
        if (scanf("%d%d%d%d", &r1, &c1, &r2, &c2) != 4) break;
        if (op[0] == 'A') {
            putchar(askConn(r1, c1, r2, c2) ? 'Y' : 'N');
            putchar('\n');
        } else {
            int on = (op[0] == 'O') ? 1 : 0;   // Open / Close
            if (c1 == c2) {
                vert[c1] = (unsigned char)on;
                updateVert(1, 1, C, c1);
            } else {
                if (c1 > c2) {
                    int t = c1; c1 = c2; c2 = t;
                    t = r1; r1 = r2; r2 = t;
                }
                // adjacent cities, so c2 == c1 + 1 and the rows agree
                if (r1 == 1) htop[c1] = (unsigned char)on;
                else hbot[c1] = (unsigned char)on;
                updateGap(1, 1, C, c1);
            }
        }
    }
    return 0;
}
