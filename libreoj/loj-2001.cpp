#include <bits/stdc++.h>
using namespace std;

/* Tree painting.
   One access in the link-cut tree colours the whole root path with one new
   colour, so every preferred path is exactly one colour class.  A segment tree
   over the DFS order keeps f(v) = number of colours on the root-v path; when a
   preferred child switches, the whole represented subtree of the affected
   preferred path top gains or loses one colour. */

static const int MAXN = 100005;
static const int LOGN = 18;

int n, m;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ec = 0;
int par_[MAXN], dep[MAXN], tin[MAXN], tout_[MAXN], timer_ = 0;
int up_[LOGN][MAXN];

int c0[MAXN], c1[MAXN], faL[MAXN];

long long mx[4 * MAXN], lz[4 * MAXN];
int baseVal[MAXN];

/* ---------- segment tree over the DFS order ---------- */
void build(int node, int l, int r) {
    lz[node] = 0;
    if (l == r) { mx[node] = baseVal[l]; return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
}

void push(int node) {
    if (lz[node]) {
        for (int k = 0; k < 2; ++k) {
            int s = node << 1 | k;
            mx[s] += lz[node];
            lz[s] += lz[node];
        }
        lz[node] = 0;
    }
}

void update(int node, int l, int r, int ql, int qr, long long d) {
    if (ql <= l && r <= qr) { mx[node] += d; lz[node] += d; return; }
    push(node);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr, d);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, d);
    mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[node];
    push(node);
    int mid = (l + r) >> 1;
    long long res = LLONG_MIN;
    if (ql <= mid) res = max(res, query(node << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, query(node << 1 | 1, mid + 1, r, ql, qr));
    return res;
}

/* ---------- link cut tree, splay only, no reversals ---------- */
bool isRoot(int x) {
    int f = faL[x];
    return f == 0 || (c0[f] != x && c1[f] != x);
}

void rotate(int x) {
    int f = faL[x], g = faL[f];
    int dir = (c1[f] == x);
    int b = dir ? c0[x] : c1[x];
    if (!isRoot(f)) {
        if (c0[g] == f) c0[g] = x; else c1[g] = x;
    }
    faL[x] = g;
    if (dir) { c0[x] = f; faL[f] = x; c1[f] = b; if (b) faL[b] = f; }
    else { c1[x] = f; faL[f] = x; c0[f] = b; if (b) faL[b] = f; }
}

void splay(int x) {
    while (!isRoot(x)) {
        int f = faL[x], g = faL[f];
        if (!isRoot(f)) {
            if ((c0[f] == x) == (c0[g] == f)) rotate(f); else rotate(x);
        }
        rotate(x);
    }
}

int leftmost(int x) {
    while (c0[x]) x = c0[x];
    return x;
}

void access(int x) {
    int y = 0;
    while (x) {
        splay(x);
        if (c1[x]) {
            int t = leftmost(c1[x]);
            update(1, 1, n, tin[t], tout_[t], 1);
        }
        if (y) {
            int t = leftmost(y);
            update(1, 1, n, tin[t], tout_[t], -1);
        }
        c1[x] = y;
        y = x;
        x = faL[x];
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }
    /* iterative dfs: parents, depths, euler intervals */
    {
        vector<int> stk;
        stk.push_back(1);
        par_[1] = 0; dep[1] = 0;
        vector<int> order;
        order.push_back(1);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (v == par_[u]) continue;
                par_[v] = u;
                dep[v] = dep[u] + 1;
                stk.push_back(v);
                order.push_back(v);
            }
        }
        /* euler in, using an explicit stack to get proper intervals */
        vector<int> it(n + 1, -1), st;
        st.push_back(1);
        tin[1] = ++timer_;
        it[1] = head[1];
        while (!st.empty()) {
            int u = st.back();
            int &p = it[u];
            bool descended = false;
            while (p != -1) {
                int e = p;
                p = nxt[e];
                int v = to[e];
                if (v == par_[u]) continue;
                tin[v] = ++timer_;
                it[v] = head[v];
                st.push_back(v);
                descended = true;
                break;
            }
            if (!descended) {
                tout_[u] = timer_;
                st.pop_back();
            }
        }
    }
    for (int i = 1; i <= n; ++i) baseVal[tin[i]] = dep[i] + 1;
    for (int i = 1; i <= n; ++i) { c0[i] = c1[i] = 0; faL[i] = par_[i]; }
    up_[0][1] = 0;
    for (int i = 2; i <= n; ++i) up_[0][i] = par_[i];
    for (int j = 1; j < LOGN; ++j)
        for (int i = 1; i <= n; ++i) up_[j][i] = up_[j - 1][up_[j - 1][i]];
    build(1, 1, n);

    auto lca = [&](int a, int b) {
        if (dep[a] < dep[b]) swap(a, b);
        int d = dep[a] - dep[b];
        for (int j = 0; j < LOGN; ++j) if (d >> j & 1) a = up_[j][a];
        if (a == b) return a;
        for (int j = LOGN - 1; j >= 0; --j)
            if (up_[j][a] != up_[j][b]) { a = up_[j][a]; b = up_[j][b]; }
        return up_[0][a];
    };

    string out;
    for (int i = 0; i < m; ++i) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int x;
            scanf("%d", &x);
            access(x);
        } else if (op == 2) {
            int x, y;
            scanf("%d %d", &x, &y);
            int l = lca(x, y);
            long long fx = query(1, 1, n, tin[x], tin[x]);
            long long fy = query(1, 1, n, tin[y], tin[y]);
            long long fl = query(1, 1, n, tin[l], tin[l]);
            long long ans = fx + fy - 2 * fl + 1;
            char buf[24];
            int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
            out.append(buf, len);
        } else {
            int x;
            scanf("%d", &x);
            long long ans = query(1, 1, n, tin[x], tout_[x]);
            char buf[24];
            int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
            out.append(buf, len);
        }
    }
    fputs(out.c_str(), stdout);
    return 0;
}
