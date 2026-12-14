#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 100005;

int n, Q;
vector<int> g[MAXN];
int tin[MAXN], tout[MAXN], nodeAt[MAXN], parent[MAXN], sz[MAXN];
int dfc;

struct BIT {
    int n;
    vector<ll> t1, t2;
    BIT(int n) : n(n), t1(n + 2, 0), t2(n + 2, 0) {}
    void add(vector<ll> &t, int i, ll v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    ll sum(vector<ll> &t, int i) {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    void rangeAdd(int l, int r, ll v) {
        add(t1, l, v); add(t1, r + 1, -v);
        add(t2, l, v * (l - 1)); add(t2, r + 1, -v * r);
    }
    ll prefix(int i) { return sum(t1, i) * i - sum(t2, i); }
    ll rangeSum(int l, int r) { return prefix(r) - prefix(l - 1); }
};

set<int> colSet[MAXN];

int main() {
    scanf("%d %d", &n, &Q);
    for (int i = 0; i < n - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        g[a].push_back(b); g[b].push_back(a);
    }
    vector<int> order;
    stack<int> st;
    st.push(1); parent[1] = 0;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        tin[u] = ++dfc;
        nodeAt[dfc] = u;
        order.push_back(u);
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i];
            if (v != parent[u]) { parent[v] = u; st.push(v); }
        }
    }
    for (int i = 1; i <= n; i++) sz[i] = 1;
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        if (parent[u]) sz[parent[u]] += sz[u];
    }
    for (int u = 1; u <= n; u++) tout[u] = tin[u] + sz[u] - 1;

    BIT bit(n);
    while (Q--) {
        int op; scanf("%d", &op);
        if (op == 1) {
            int x, c; scanf("%d %d", &x, &c);
            set<int> &s = colSet[c];
            auto it = s.lower_bound(tin[x]);
            bool anc = false;
            if (it != s.begin()) {
                --it;
                int a = nodeAt[*it];
                if (tout[a] >= tin[x]) anc = true;
            }
            if (anc) continue;
            it = s.lower_bound(tin[x]);
            while (it != s.end() && *it <= tout[x]) {
                int y = nodeAt[*it];
                bit.rangeAdd(tin[y], tout[y], -1);
                it = s.erase(it);
            }
            bit.rangeAdd(tin[x], tout[x], 1);
            s.insert(tin[x]);
        } else {
            int x; scanf("%d", &x);
            printf("%lld\n", bit.rangeSum(tin[x], tout[x]));
        }
    }
    return 0;
}
// Time: O(Q log n), Memory: O(n + Q)
