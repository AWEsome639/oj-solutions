#include <bits/stdc++.h>
using namespace std;

const int MAXN = 205; // 2 * n, n <= 100
vector<int> g[MAXN], rg[MAXN];
bool used[MAXN];
int comp[MAXN];
vector<int> order;

void add_impl(int u, int v) {
    g[u].push_back(v);
    rg[v].push_back(u);
}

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
    cin.tie(0);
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
        // 变量: 0..n-1 表示材料i用满式, n..2n-1 表示材料i用汉式
        // 每个评审员: (a or b) 等价于 (!a -> b) 和 (!b -> a)
        for (int i = 0; i < m; ++i) {
            string s1, s2;
            cin >> s1 >> s2;
            int x = stoi(s1.substr(1)) - 1;
            int y = stoi(s2.substr(1)) - 1;
            bool is_m1 = (s1[0] == 'm');
            bool is_m2 = (s2[0] == 'm');
            // 变量编号: 满式: x, 汉式: x+n
            int a = is_m1 ? x : x + n;
            int b = is_m2 ? y : y + n;
            // !a -> b
            int na = (a < n) ? a + n : a - n;
            int nb = (b < n) ? b + n : b - n;
            add_impl(na, b);
            add_impl(nb, a);
        }
        // Kosaraju SCC
        order.clear();
        memset(used, 0, sizeof(used));
        for (int i = 0; i < N; ++i) {
            if (!used[i]) dfs1(i);
        }
        memset(comp, -1, sizeof(comp));
        int cid = 0;
        for (int i = N - 1; i >= 0; --i) {
            int v = order[i];
            if (comp[v] == -1) dfs2(v, cid++);
        }
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (comp[i] == comp[i + n]) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "GOOD" : "BAD") << '\n';
    }
    return 0;
}
