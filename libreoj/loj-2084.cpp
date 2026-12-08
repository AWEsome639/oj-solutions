// LOJ 2084 "NOI2016" grid
//
// Answer is always one of {-1,0,1,2} when there are at least 3 fleas:
//   -1 : fewer than 2 fleas, or exactly 2 adjacent fleas (removing one leaves
//        at most one flea, so two fleas can never be separated);
//    0 : the free cells are already disconnected;
//    1 : the free-cell graph has an articulation point (remove that flea);
//    2 : otherwise.  Upper bound 2: with >=3 fleas one can always isolate a
//        flea next to a corner side / obstacle side with at most two removals
//        (standard NOI2016 argument).
//
// The grid is huge (n,m up to 1e9) but only c <= 1e5 cells are blocked.  A
// flea that is at Chebyshev distance >= 3 from every obstacle and from the
// border has a completely free 3x3 neighbourhood, hence is not an
// articulation point.  Therefore only cells within distance 2 of an obstacle
// (plus a constant-size frame near the four corners, plus the projections of
// every obstacle row/column onto the four borders) can matter.  We collect
// exactly those O(c) cells and connect *consecutive free collected cells in
// each row and in each column*.  Between two consecutive collected free cells
// of a row there is no obstacle (every obstacle of that row is collected), so
// the straight segment is a valid free path; conversely every free run of a
// row that contains collected cells is represented.  The resulting sparse
// graph preserves connectivity and articulation points of the huge grid.
//
// Complexity: O(c log c) per test, O(c) memory.

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

static int N, M, C;
static vector<pii> obs;

struct Pt {
    int x, y;
    int blocked;  // 1 = obstacle, 0 = free candidate
    int id;       // graph id, 0 means obstacle / unused
};

static bool cmpRow(const Pt &a, const Pt &b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y != b.y) return a.y < b.y;
    return a.blocked > b.blocked;  // obstacle first for deduplication
}

static bool cmpCol(const Pt &a, const Pt &b) {
    if (a.y != b.y) return a.y < b.y;
    if (a.x != b.x) return a.x < b.x;
    return a.blocked > b.blocked;
}

static inline int readInt() {
    int x = 0;
    char ch = (char)getchar();
    while (ch < '0' || ch > '9') ch = (char)getchar();
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - '0');
        ch = (char)getchar();
    }
    return x;
}

// ---------------- graph ----------------
static vector<int> head, to, nxt;
static int edgeCnt;

static inline void addEdge(int u, int v) {
    to.push_back(v);
    nxt.push_back(head[u]);
    head[u] = edgeCnt;
    ++edgeCnt;
    to.push_back(u);
    nxt.push_back(head[v]);
    head[v] = edgeCnt;
    ++edgeCnt;
}

// Returns 1 if the free-cell graph has an articulation point, else 0.
// Also returns 0 if the graph is disconnected (answer 0 handled by caller).
static int hasCut(int K) {
    vector<int> dfn(K + 1, 0), low(K + 1, 0), par(K + 1, 0), it(K + 1, 0);
    vector<int> child(K + 1, 0);
    vector<char> iscut(K + 1, 0);
    vector<int> st;
    st.reserve(K);
    int timer = 0;
    dfn[1] = low[1] = ++timer;
    par[1] = 0;
    it[1] = head[1];
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        int e = it[u];
        if (e == -1) {
            st.pop_back();
            int p = par[u];
            if (p != 0) {
                if (low[u] < low[p]) low[p] = low[u];
                if (low[u] >= dfn[p] && par[p] != 0) iscut[p] = 1;
            }
            continue;
        }
        it[u] = nxt[e];
        int v = to[e];
        if (v == par[u]) continue;
        if (dfn[v] == 0) {
            par[v] = u;
            ++child[u];
            dfn[v] = low[v] = ++timer;
            it[v] = head[v];
            st.push_back(v);
        } else {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
    if (timer != K) return -1;  // disconnected
    if (child[1] > 1) iscut[1] = 1;
    for (int i = 1; i <= K; ++i)
        if (iscut[i]) return 1;
    return 0;
}

// Check whether there are exactly two fleas and they are adjacent.
// Precondition: total number of fleas is exactly 2.
static int twoFleasAdjacent(ll n, ll m, const vector<pii> &o) {
    vector<pii> a = o;
    sort(a.begin(), a.end());
    int fx[2], fy[2], k = 0;
    for (ll i = 1; i <= n; ++i) {
        for (ll j = 1; j <= m; ++j) {
            if (k < 2) {
                bool blocked = binary_search(a.begin(), a.end(), pii((int)i, (int)j));
                if (!blocked) {
                    fx[k] = (int)i;
                    fy[k] = (int)j;
                    ++k;
                }
            }
        }
    }
    if (k != 2) return 0;
    int d = (fx[0] > fx[1] ? fx[0] - fx[1] : fx[1] - fx[0]) +
            (fy[0] > fy[1] ? fy[0] - fy[1] : fy[1] - fy[0]);
    return d == 1;
}

// n == 1 or m == 1: the grid is a path.
static int solvePath(ll len, const vector<pii> &o, int useY) {
    vector<ll> pos;
    pos.reserve(o.size());
    for (size_t i = 0; i < o.size(); ++i)
        pos.push_back(useY ? (ll)o[i].second : (ll)o[i].first);
    sort(pos.begin(), pos.end());
    int runs = 0;
    ll cur = 1;
    for (size_t i = 0; i < pos.size(); ++i) {
        ll p = pos[i];
        if (p > cur) ++runs;
        cur = p + 1;
    }
    if (cur <= len) ++runs;
    if (runs >= 2) return 0;
    return 1;  // at least 3 fleas in one run: remove an inner flea
}

int main() {
    int T = readInt();
    while (T--) {
        ll n = readInt(), m = readInt();
        int c = readInt();
        obs.clear();
        obs.reserve(c);
        for (int i = 0; i < c; ++i) {
            int x = readInt(), y = readInt();
            obs.push_back(pii(x, y));
        }
        ll fleas = n * m - (ll)c;
        if (fleas <= 1) {
            puts("-1");
            continue;
        }
        if (fleas == 2) {
            if (twoFleasAdjacent(n, m, obs)) puts("-1");
            else puts("0");
            continue;
        }
        if (n == 1) {
            printf("%d\n", solvePath(m, obs, 1));
            continue;
        }
        if (m == 1) {
            printf("%d\n", solvePath(n, obs, 0));
            continue;
        }
        if (c == 0) {
            puts("2");
            continue;
        }

        N = (int)n;
        M = (int)m;
        C = c;
        vector<Pt> a;
        a.reserve((size_t)29 * c + 200);

        for (int i = 0; i < c; ++i) {
            int x = obs[i].first, y = obs[i].second;
            a.push_back(Pt{x, y, 1, 0});
            for (int dx = -2; dx <= 2; ++dx) {
                int xx = x + dx;
                if (xx < 1 || xx > N) continue;
                for (int dy = -2; dy <= 2; ++dy) {
                    int yy = y + dy;
                    if (yy < 1 || yy > M) continue;
                    a.push_back(Pt{xx, yy, 0, 0});
                }
            }
            // projections of this obstacle row/column onto the borders
            a.push_back(Pt{1, y, 0, 0});
            a.push_back(Pt{N, y, 0, 0});
            a.push_back(Pt{x, 1, 0, 0});
            a.push_back(Pt{x, M, 0, 0});
        }
        {
            const int cx[4] = {1, 1, N, N};
            const int cy[4] = {1, M, 1, M};
            for (int t = 0; t < 4; ++t) {
                for (int dx = -2; dx <= 2; ++dx) {
                    int xx = cx[t] + dx;
                    if (xx < 1 || xx > N) continue;
                    for (int dy = -2; dy <= 2; ++dy) {
                        int yy = cy[t] + dy;
                        if (yy < 1 || yy > M) continue;
                        a.push_back(Pt{xx, yy, 0, 0});
                    }
                }
            }
        }

        sort(a.begin(), a.end(), cmpRow);
        // deduplicate cells; obstacles win over free copies
        {
            size_t w = 0;
            for (size_t i = 0; i < a.size(); ++i) {
                if (w == 0 || a[i].x != a[w - 1].x || a[i].y != a[w - 1].y)
                    a[w++] = a[i];
            }
            a.resize(w);
        }

        int K = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            if (a[i].blocked) {
                a[i].id = 0;
            } else {
                a[i].id = ++K;
            }
        }

        head.assign(K + 1, -1);
        to.clear();
        nxt.clear();
        to.reserve((size_t)4 * K + 16);
        nxt.reserve((size_t)4 * K + 16);
        edgeCnt = 0;

        // horizontal edges between consecutive collected free cells
        for (size_t i = 1; i < a.size(); ++i) {
            if (a[i].x == a[i - 1].x && a[i].blocked == 0 && a[i - 1].blocked == 0)
                addEdge(a[i].id, a[i - 1].id);
        }
        // vertical edges
        sort(a.begin(), a.end(), cmpCol);
        for (size_t i = 1; i < a.size(); ++i) {
            if (a[i].y == a[i - 1].y && a[i].blocked == 0 && a[i - 1].blocked == 0)
                addEdge(a[i].id, a[i - 1].id);
        }

        if (K == 0) {
            puts("0");
            continue;
        }
        int r = hasCut(K);
        if (r == -1) puts("0");
        else if (r == 1) puts("1");
        else puts("2");
    }
    return 0;
}
