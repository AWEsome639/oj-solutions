#include <bits/stdc++.h>
using namespace std;

const int MAXN = 205;
vector<int> g[MAXN], rg[MAXN];
bool used[MAXN];
int comp[MAXN];
vector<int> order;

void dfs1(int v) {
    used[v] = true;
    for (int to : g[v]) {
        if (!used[to]) dfs1(to);
    }
    order.push_back(v);
}

void dfs2(int v, int c) {
    comp[v] = c;
    for (int to : rg[v]) {
        if (comp[to] == -1) dfs2(to, c);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int K;
    cin >> K;
    while (K--) {
        int n, m;
        cin >> n >> m;
        int N = 2 * n;
        for (int i = 0; i < N; ++i) {
            g[i].clear();
            rg[i].clear();
        }

        auto node_id = [&](int var, bool val) {
            // var: 0..n-1, val: true = 满, false = 汉
            // node for literal: var*2 + (val ? 0 : 1)
            return var * 2 + (val ? 0 : 1);
        };

        auto neg = [&](int node) {
            return node ^ 1;
        };

        for (int j = 0; j < m; ++j) {
            string a, b;
            cin >> a >> b;
            int ia = stoi(a.substr(1)) - 1;
            int ib = stoi(b.substr(1)) - 1;
            bool va = (a[0] == 'm');
            bool vb = (b[0] == 'm');
            int la = node_id(ia, va);
            int lb = node_id(ib, vb);
            // clause (la OR lb) => (!la -> lb) and (!lb -> la)
            g[neg(la)].push_back(lb);
            rg[lb].push_back(neg(la));
            g[neg(lb)].push_back(la);
            rg[la].push_back(neg(lb));
        }

        order.clear();
        fill(used, used + N, false);
        for (int i = 0; i < N; ++i) {
            if (!used[i]) dfs1(i);
        }

        fill(comp, comp + N, -1);
        int cid = 0;
        for (int i = N - 1; i >= 0; --i) {
            int v = order[i];
            if (comp[v] == -1) {
                dfs2(v, cid++);
            }
        }

        bool ok = true;
        for (int i = 0; i < n; ++i) {
            int a = node_id(i, true);
            int b = node_id(i, false);
            if (comp[a] == comp[b]) {
                ok = false;
                break;
            }
        }

        cout << (ok ? "GOOD" : "BAD") << '\n';
    }

    return 0;
}
