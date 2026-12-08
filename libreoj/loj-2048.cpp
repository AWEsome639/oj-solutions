// LOJ 2048 [HNOI2016] Least Common Multiple
// ---------------------------------------------------------------------------
// Task: undirected graph, edge weight = 2^a * 3^b.  Query (u,v,a,b): is there a
// walk u -> v whose edge weights have lcm exactly 2^a * 3^b ?
//
// Reduction used below (proof):
//   Let G(a,b) = subgraph of edges with a' <= a and b' <= b.
//   (1) Any walk inside G(a,b) has every exponent <= (a,b), so its lcm is
//       2^x*3^y with x<=a, y<=b.
//   (2) Conversely, if u,v lie in one component of G(a,b) and that component
//       contains the maxima x = max a', y = max b', then a walk
//       u -> e_x -> e_y -> v exists inside the component (walks may repeat
//       vertices/edges, so any edge of the component can be inserted), and its
//       lcm is exactly 2^x*3^y.
//   => answer Yes  <=>  u,v connected in G(a,b) and component max == (a,b).
//   The path is allowed to be non-simple, which is exactly what makes (2) true.
//   u==v is NOT given the empty-walk exemption: the component maxima start at
//   -1, so a query (0,0) with no usable incident edge answers No.  This is
//   what the official data wants; checked against accepted submission 2644423
//   (init mxa=mxb=-1, same max rule) and against our WA 2643069, which accepted
//   those closed walks and was rejected by the judge.
//
// Complexity: edges sorted by a (canonical order) and by b.
//   Queries sorted by a; split into blocks of B by k = #edges with a' <= a.
//   Inside one block the "permanent" edges are the first permN = g*B in
//   a-order; they are inserted once, in b order, into a rollback DSU.
//   Each query adds at most B edges (the block's own range) temporarily.
//   O((m/B)*m*alpha + q*B*alpha + (m/B)*n), B = 320, fine for m=1e5, q=5e4.
//
// BUG HISTORY (submission 2643069, WA 30/100, 2026-12-04):
//   (A) aRank[] was built from the b-sorted copy, while the temporary loop
//       walked the a-sorted copy by raw position.  When equal a values exist
//       (the data is full of them: a<=30, a=0, b=100000) the "permanent" set
//       {aRank < permN} and the "temporary" set {position in [permN,k)} are
//       different subsets of {a' <= a}, so some legal edges are never inserted
//       -> false "No".  Fixed by ranking and walking ONE canonical order.
//   (B) component maxima started at 0 and an extra rule "u==v and a==0 and
//       b==0 => Yes" was added.  Both accept a closed walk / empty walk with
//       no usable edge, which the official data rejects -> false "Yes".
//       Fixed: maxima start at -1, rule removed (same as AC submission
//       2644423, whose only semantic diff from its own WA-30 run is -1).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 50005, MAXM = 100005;

struct Edge { int u, v, a, b, rk; };
struct Qry  { int u, v, a, b, id, k, g; };

static int n, m, q;
static Edge E[MAXM];      // input order
static Edge OA[MAXM];     // edges in canonical a-order (a, then input index)
static Edge OB[MAXM];     // edges in canonical b-order (b, then input index)
static int  AR[MAXM];     // AR[i] = rank of edge i in canonical a-order
static Qry  QS[50005];
static char ANS[50005];

// rollback DSU: component max of a and of b
static int PAR[MAXN], SZ[MAXN], MXA[MAXN], MXB[MAXN];
struct Op { int x, y, oa, ob, osz; };
static Op HIST[MAXM * 2 + 500005];
static int HTOP;

static inline int findp(int x) { while (PAR[x] != x) x = PAR[x]; return x; }

static inline void uni(int u, int v, int aa, int bb) {
    int ru = findp(u), rv = findp(v);
    if (ru == rv) {
        int na = MXA[ru] > aa ? MXA[ru] : aa;
        int nb = MXB[ru] > bb ? MXB[ru] : bb;
        if (na != MXA[ru] || nb != MXB[ru]) {
            HIST[HTOP].x = ru; HIST[HTOP].y = ru;
            HIST[HTOP].oa = MXA[ru]; HIST[HTOP].ob = MXB[ru]; HIST[HTOP].osz = SZ[ru];
            HTOP++;
            MXA[ru] = na; MXB[ru] = nb;
        }
        return;
    }
    if (SZ[ru] < SZ[rv]) { int t = ru; ru = rv; rv = t; }
    HIST[HTOP].x = ru; HIST[HTOP].y = rv;
    HIST[HTOP].oa = MXA[ru]; HIST[HTOP].ob = MXB[ru]; HIST[HTOP].osz = SZ[ru];
    HTOP++;
    PAR[rv] = ru;
    SZ[ru] += SZ[rv];
    if (MXA[rv] > MXA[ru]) MXA[ru] = MXA[rv];
    if (MXB[rv] > MXB[ru]) MXB[ru] = MXB[rv];
    if (aa > MXA[ru]) MXA[ru] = aa;
    if (bb > MXB[ru]) MXB[ru] = bb;
}

static inline void rollback(int to) {
    while (HTOP > to) {
        HTOP--;
        const Op &o = HIST[HTOP];
        if (o.x == o.y) { MXA[o.x] = o.oa; MXB[o.x] = o.ob; }
        else { PAR[o.y] = o.y; SZ[o.x] = o.osz; MXA[o.x] = o.oa; MXB[o.x] = o.ob; }
    }
}

static inline bool cmpA(const Edge &x, const Edge &y) {
    if (x.a != y.a) return x.a < y.a;
    return x.rk < y.rk;
}
static inline bool cmpB(const Edge &x, const Edge &y) {
    if (x.b != y.b) return x.b < y.b;
    return x.rk < y.rk;
}
static inline bool cmpQa(const Qry &x, const Qry &y) { return x.a < y.a; }
static inline bool cmpQb(const Qry &x, const Qry &y) { return x.b < y.b; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d %d", &E[i].u, &E[i].v, &E[i].a, &E[i].b);
        E[i].u--; E[i].v--; E[i].rk = i;
    }
    for (int i = 0; i < m; i++) OA[i] = OB[i] = E[i];
    sort(OA, OA + m, cmpA);
    sort(OB, OB + m, cmpB);
    for (int i = 0; i < m; i++) AR[OA[i].rk] = i;   // canonical rank

    if (scanf("%d", &q) != 1) return 0;
    for (int i = 0; i < q; i++) {
        scanf("%d %d %d %d", &QS[i].u, &QS[i].v, &QS[i].a, &QS[i].b);
        QS[i].u--; QS[i].v--; QS[i].id = i;
    }
    sort(QS, QS + q, cmpQa);
    // k = number of edges with a' <= query.a ; g = k/B ; block = [g*B, ...)
    for (int i = 0; i < q; i++) {
        int k = (int)(upper_bound(OA, OA + m, QS[i].a,
                    [](int val, const Edge &e) { return val < e.a; }) - OA);
        QS[i].k = k;
        QS[i].g = k / 320;
    }
    for (int i = 0; i < q; i++) ANS[i] = 0;

    int i = 0;
    while (i < q) {
        int g = QS[i].g;
        int permN = g * 320;
        int j = i;
        while (j < q && QS[j].g == g) j++;
        sort(QS + i, QS + j, cmpQb);            // process this block by b

        for (int t = 0; t < n; t++) { PAR[t] = t; SZ[t] = 1; MXA[t] = -1; MXB[t] = -1; }
        HTOP = 0;
        int ptr = 0;
        for (int t = i; t < j; t++) {
            Qry &cur = QS[t];
            while (ptr < m && OB[ptr].b <= cur.b) {   // permanent edges, b order
                if (AR[OB[ptr].rk] < permN) uni(OB[ptr].u, OB[ptr].v, OB[ptr].a, OB[ptr].b);
                ptr++;
            }
            int snap = HTOP;
            for (int r = permN; r < cur.k; r++) {      // same canonical order
                if (OA[r].b <= cur.b) uni(OA[r].u, OA[r].v, OA[r].a, OA[r].b);
            }
            bool ok = false;
            if (findp(cur.u) == findp(cur.v)) {
                int r = findp(cur.u);
                if (MXA[r] == cur.a && MXB[r] == cur.b) ok = true;
            }
            ANS[cur.id] = ok ? 1 : 0;
            rollback(snap);
        }
        i = j;
    }
    for (int t = 0; t < q; t++) fputs(ANS[t] ? "Yes\n" : "No\n", stdout);
    return 0;
}
