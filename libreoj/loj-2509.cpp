#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 500005;

int n;
int a[MAXN];
ll w[MAXN];
int fa[MAXN], sz[MAXN];
ll sumW[MAXN], ans[MAXN];
int color[MAXN]; // 0 unvisited, 1 visiting, 2 done
vector<int> ch[MAXN];

int find(int x) {
    while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; }
    return x;
}

bool dfs(int u) {
    color[u] = 1;
    for (int v : ch[u]) {
        if (color[v] == 1) return false;
        if (!color[v] && !dfs(v)) return false;
    }
    color[u] = 2;
    return true;
}

struct Item {
    int id;
    int sz;
    ll w;
};

struct Cmp {
    bool operator()(const Item& x, const Item& y) const {
        // min-heap by average weight w/sz: priority_queue is a max-heap,
        // so return true when x has a larger average and belongs below y.
        return x.w * y.sz > y.w * x.sz;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> w[i];

    // build parent forest and detect cycles (a_u = 0 means virtual root 0)
    for (int i = 1; i <= n; i++)
        if (a[i] != 0) ch[a[i]].push_back(i);

    for (int i = 1; i <= n; i++) {
        if (a[i] == 0) {
            if (!dfs(i)) { cout << -1 << '\n'; return 0; }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (!color[i]) { cout << -1 << '\n'; return 0; }
    }

    for (int i = 1; i <= n; i++) {
        fa[i] = i; sz[i] = 1; sumW[i] = w[i]; ans[i] = w[i];
    }
    fa[0] = 0; sz[0] = 0; sumW[0] = 0; ans[0] = 0;

    priority_queue<Item, vector<Item>, Cmp> pq;
    for (int i = 1; i <= n; i++) pq.push(Item{i, 1, w[i]});

    while (!pq.empty()) {
        Item s = pq.top(); pq.pop();
        int x = find(s.id);
        if (x != s.id || sz[x] != s.sz) continue; // stale entry
        int p = find(a[x]);
        if (p == x) continue; // virtual root group
        // merge group x right after group p
        ans[p] = ans[p] + ans[x] + (ll)sz[p] * sumW[x];
        sumW[p] += sumW[x];
        sz[p] += sz[x];
        fa[x] = p;
        pq.push(Item{p, sz[p], sumW[p]});
    }

    cout << ans[0] << '\n';
    return 0;
}
