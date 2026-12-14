#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    // r[i] = happiness of employee i
    vector<long long> r(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%lld", &r[i]);

    // child[k] holds all direct subordinates of k
    vector<vector<int>> child(n + 1);
    vector<char> hasParent(n + 1, 0);
    for (int i = 0; i < n - 1; ++i) {
        int l, k;
        if (scanf("%d %d", &l, &k) != 2) break;
        // k is the direct boss of l
        child[k].push_back(l);
        hasParent[l] = 1;
    }

    // the root (headmaster) is the only node without a boss
    int root = 1;
    for (int i = 1; i <= n; ++i) {
        if (!hasParent[i]) { root = i; break; }
    }

    // dpGo[u]   : best value in subtree of u when u attends
    // dpStay[u] : best value in subtree of u when u does not attend
    vector<long long> dpGo(n + 1, 0), dpStay(n + 1, 0);

    // iterative post-order traversal (avoids deep recursion)
    vector<int> order;
    order.reserve(n);
    vector<int> stk;
    stk.push_back(root);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        order.push_back(u);
        for (size_t j = 0; j < child[u].size(); ++j) stk.push_back(child[u][j]);
    }

    // process children before parents
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        long long go = r[u];   // u attends, so every subordinate must be absent
        long long stay = 0;    // u absent, subordinates are free to choose
        for (size_t j = 0; j < child[u].size(); ++j) {
            int v = child[u][j];
            go += dpStay[v];
            stay += max(dpGo[v], dpStay[v]);
        }
        dpGo[u] = go;
        dpStay[u] = stay;
    }

    printf("%lld\n", max(dpGo[root], dpStay[root]));
    return 0;
}
