#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const long long INF = 1000000000000000LL;
static const int LOGMAX = 20;

static int n, m;
static long long costv[MAXN];
static int par[MAXN], dep[MAXN];
static vector<int> adj[MAXN];
static long long f0[MAXN], f1[MAXN];
static long long sumOne[MAXN], sumMin[MAXN];

struct Mat {
    long long a[2][2];
};

static int up_[LOGMAX][MAXN];
static Mat tr[LOGMAX][MAXN];
static int lg;

static inline long long addSafe(long long x, long long y) {
    if (x >= INF || y >= INF) return INF;
    long long s = x + y;
    if (s >= INF) return INF;
    return s;
}

static Mat mulMat(const Mat &A, const Mat &B) {
    Mat C;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            long long best = INF;
            for (int k = 0; k < 2; k++) {
                long long v = addSafe(A.a[i][k], B.a[k][j]);
                if (v < best) best = v;
            }
            C.a[i][j] = best;
        }
    }
    return C;
}

static void applyMat(const Mat &M, long long &x, long long &y) {
    long long nx = min(addSafe(M.a[0][0], x), addSafe(M.a[0][1], y));
    long long ny = min(addSafe(M.a[1][0], x), addSafe(M.a[1][1], y));
    x = nx;
    y = ny;
}

static int liftNode(int u, int d) {
    for (int k = 0; k < lg; k++) {
        if ((d >> k) & 1) u = up_[k][u];
    }
    return u;
}

static int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = liftNode(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int k = lg - 1; k >= 0; k--) {
        if (up_[k][a] != up_[k][b]) {
            a = up_[k][a];
            b = up_[k][b];
        }
    }
    return par[a];
}

static void liftVec(int &u, long long &x, long long &y, int d) {
    for (int k = 0; k < lg; k++) {
        if ((d >> k) & 1) {
            applyMat(tr[k][u], x, y);
            u = up_[k][u];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string typeTag;
    if (!(cin >> n >> m >> typeTag)) return 0;
    for (int i = 1; i <= n; i++) cin >> costv[i];

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Build parent/depth with an explicit stack.
    vector<int> order;
    order.reserve(n);
    par[1] = 0;
    dep[1] = 0;
    vector<int> stk;
    stk.reserve(n);
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v != par[u]) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                stk.push_back(v);
            }
        }
    }

    // Subtree DP: f0 = not garrisoned (all children garrisoned),
    //            f1 = garrisoned (children free).
    for (int i = 0; i < n; i++) {
        int u = order[i];
        f0[u] = 0;
        f1[u] = 0;
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        f0[u] = sumOne[u];
        f1[u] = costv[u] + sumMin[u];
        if (par[u] != 0) {
            int p = par[u];
            sumOne[p] += f1[u];
            long long mn = f0[u] < f1[u] ? f0[u] : f1[u];
            sumMin[p] += mn;
        }
    }

    lg = 1;
    while ((1 << lg) <= n) lg++;
    lg++;

    for (int k = 0; k < lg; k++) {
        up_[k][0] = 0;
        tr[k][0].a[0][0] = 0;
        tr[k][0].a[0][1] = INF;
        tr[k][0].a[1][0] = INF;
        tr[k][0].a[1][1] = 0;
    }

    up_[0][1] = 0;
    tr[0][1].a[0][0] = 0;
    tr[0][1].a[0][1] = INF;
    tr[0][1].a[1][0] = INF;
    tr[0][1].a[1][1] = 0;

    for (int u = 2; u <= n; u++) {
        int p = par[u];
        long long c0 = sumOne[p] - f1[u];
        long long c1 = costv[p] + sumMin[p] - min(f0[u], f1[u]);
        up_[0][u] = p;
        tr[0][u].a[0][0] = INF;
        tr[0][u].a[0][1] = c0;
        tr[0][u].a[1][0] = c1;
        tr[0][u].a[1][1] = c1;
    }

    for (int k = 1; k < lg; k++) {
        for (int u = 1; u <= n; u++) {
            int mid = up_[k - 1][u];
            up_[k][u] = up_[k - 1][mid];
            tr[k][u] = mulMat(tr[k - 1][mid], tr[k - 1][u]);
        }
    }

    string out;
    out.reserve((size_t)m * 8);

    for (int qi = 0; qi < m; qi++) {
        int a, x, b, y;
        cin >> a >> x >> b >> y;

        long long va0 = f0[a], va1 = f1[a];
        if (x == 0) va1 = INF;
        else va0 = INF;

        long long vb0 = f0[b], vb1 = f1[b];
        if (y == 0) vb1 = INF;
        else vb0 = INF;

        int c = lca(a, b);
        long long fc0, fc1;

        if (c == a) {
            int cb = b;
            long long u0 = vb0, u1 = vb1;
            liftVec(cb, u0, u1, dep[b] - dep[c] - 1);

            long long g0 = sumOne[c] + u1 - f1[cb];
            long long g1 = costv[c] + sumMin[c] + min(u0, u1) - min(f0[cb], f1[cb]);
            fc0 = g0;
            fc1 = g1;
            if (x == 0) fc1 = INF;
            else fc0 = INF;
        } else if (c == b) {
            int ca = a;
            long long u0 = va0, u1 = va1;
            liftVec(ca, u0, u1, dep[a] - dep[c] - 1);

            long long g0 = sumOne[c] + u1 - f1[ca];
            long long g1 = costv[c] + sumMin[c] + min(u0, u1) - min(f0[ca], f1[ca]);
            fc0 = g0;
            fc1 = g1;
            if (y == 0) fc1 = INF;
            else fc0 = INF;
        } else {
            int ca = a, cb = b;
            long long ua0 = va0, ua1 = va1;
            long long ub0 = vb0, ub1 = vb1;
            liftVec(ca, ua0, ua1, dep[a] - dep[c] - 1);
            liftVec(cb, ub0, ub1, dep[b] - dep[c] - 1);

            long long g0 = sumOne[c] + (ua1 - f1[ca]) + (ub1 - f1[cb]);
            long long g1 = costv[c] + sumMin[c]
                         + (min(ua0, ua1) - min(f0[ca], f1[ca]))
                         + (min(ub0, ub1) - min(f0[cb], f1[cb]));
            fc0 = g0;
            fc1 = g1;
        }

        int rc = c;
        liftVec(rc, fc0, fc1, dep[c]);
        long long ans = min(fc0, fc1);
        if (ans >= INF) out += "-1\n";
        else {
            out += to_string(ans);
            out += '\n';
        }
    }

    cout << out;
    return 0;
}
