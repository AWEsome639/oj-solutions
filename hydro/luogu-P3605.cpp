#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &p[i]);

    vector<vector<int> > ch(n + 1);
    for (int i = 2; i <= n; ++i) {
        int f;
        scanf("%d", &f);
        ch[f].push_back(i);
    }

    // Euler tour: the subtree of u occupies positions [tin[u], tout[u]]
    vector<int> tin(n + 1, 0), tout(n + 1, 0), it(n + 1, 0);
    vector<int> stk;
    int timer = 0;
    stk.push_back(1);
    tin[1] = ++timer;
    while (!stk.empty()) {
        int u = stk.back();
        if (it[u] < (int)ch[u].size()) {
            int v = ch[u][it[u]++];
            tin[v] = ++timer;
            stk.push_back(v);
        } else {
            tout[u] = timer;
            stk.pop_back();
        }
    }

    // Fenwick tree over Euler positions
    vector<int> bit(n + 2, 0);

    // Process cows from the strongest to the weakest, so the Fenwick tree
    // holds exactly the cows strictly stronger than the current one.
    vector<int> id(n);
    for (int i = 0; i < n; ++i) id[i] = i + 1;
    sort(id.begin(), id.end(), [&](int a, int b) { return p[a] > p[b]; });

    vector<int> ans(n + 1, 0);
    for (int k = 0; k < n; ++k) {
        int u = id[k];
        // Count marked positions inside the subtree interval [tin[u], tout[u]]
        int s = 0;
        for (int i = tout[u]; i > 0; i -= i & (-i)) s += bit[i];
        for (int i = tin[u] - 1; i > 0; i -= i & (-i)) s -= bit[i];
        ans[u] = s;
        for (int i = tin[u]; i <= n; i += i & (-i)) bit[i] += 1;
    }

    string out;
    out.reserve((size_t)n * 7);
    for (int i = 1; i <= n; ++i) {
        out += to_string(ans[i]);
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
