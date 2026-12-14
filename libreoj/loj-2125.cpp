#include <bits/stdc++.h>
using namespace std;

/* Every operation becomes a range add on the Euler interval of a subtree
   (point query later):
     op1 x a : val[x] += a  -> every query z inside subtree(x) grows by a
     op2 x a : val[y] += a for y in subtree(x)
               -> query(z) for z in subtree(x) grows by a*(dep[z]-dep[x]+1)
   Keep two Fenwick trees for range-add / point-query: one holding the
   coefficient of dep[z] and one holding the constant part. */

static const int MAXN = 100005;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
int tin[MAXN], tout[MAXN], dep[MAXN], timer_;

void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

long long bit1[MAXN + 2], bit2[MAXN + 2];
int N;

void bitAdd(long long* b, int i, long long v) {
    for (; i <= N + 1; i += i & -i) b[i] += v;
}
void rangeAdd(long long* b, int l, int r, long long v) {
    bitAdd(b, l, v); bitAdd(b, r + 1, -v);
}
long long bitSum(long long* b, int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += b[i];
    return s;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 1 + 1) return 0;
    N = n;
    memset(head, -1, sizeof(head));
    vector<long long> val(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &val[i]);
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v); addEdge(v, u);
    }

    vector<int> par(n + 1, 0), it(n + 1, 0), st;
    st.push_back(1);
    par[1] = 0; dep[1] = 0;
    tin[1] = ++timer_;
    it[1] = head[1];
    while (!st.empty()) {
        int u = st.back();
        int e = it[u];
        while (e != -1 && (to[e] == par[u] || tin[to[e]] != 0)) e = nxt[e];
        if (e == -1) {
            tout[u] = timer_;
            st.pop_back();
            continue;
        }
        it[u] = nxt[e];
        int v = to[e];
        par[v] = u; dep[v] = dep[u] + 1;
        tin[v] = ++timer_;
        it[v] = head[v];
        st.push_back(v);
    }

    /* Initial values are a CONSTANT contribution to every query inside
       subtree(y), so they go to bit2 only (coefficient of dep is 0).
       Using the op2 (subtree-add) weight here is wrong: it multiplies by
       (1 - dep[y]) and then dep[x] again, which over-counts. */
    for (int y = 1; y <= n; ++y) {
        rangeAdd(bit2, tin[y], tout[y], val[y]);
    }

    for (int q = 0; q < m; ++q) {
        int op, x;
        if (scanf("%d %d", &op, &x) != 1 + 1) break;
        if (op == 1) {
            long long a;
            scanf("%lld", &a);
            rangeAdd(bit2, tin[x], tout[x], a);
        } else if (op == 2) {
            long long a;
            scanf("%lld", &a);
            rangeAdd(bit1, tin[x], tout[x], a);
            rangeAdd(bit2, tin[x], tout[x], a * (1LL - dep[x]));
        } else {
            long long ans = bitSum(bit1, tin[x]) * (long long)dep[x] + bitSum(bit2, tin[x]);
            printf("%lld\n", ans);
        }
    }
    return 0;
}
