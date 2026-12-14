#include <bits/stdc++.h>
using namespace std;

/* Leadership tree (FJOI2018 leadership group problem).
   Find the largest node subset such that whenever u is an ancestor of v
   inside the subset, w[u] <= w[v].
   Tree LIS with small-to-large multiset merging.
   For each node u maintain a multiset of the greedy selected weights in its
   subtree. After merging children, insert w[u]; then remove the largest
   element strictly smaller than w[u] (the element just before lower_bound).
   The answer is the size of the root multiset. */

static const int MAXN = 200005;

int n;
int w[MAXN];
vector<int> ch[MAXN];
multiset<int> S[MAXN];

void dfs(int u) {
    for (int v : ch[u]) {
        dfs(v);
        if (S[u].size() < S[v].size()) swap(S[u], S[v]);
        for (int x : S[v]) S[u].insert(x);
    }
    S[u].insert(w[u]);
    auto it = S[u].lower_bound(w[u]);
    if (it != S[u].begin()) S[u].erase(prev(it));
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &w[i]);
    for (int i = 2; i <= n; ++i) {
        int p;
        scanf("%d", &p);
        ch[p].push_back(i);
    }
    dfs(1);
    printf("%d\n", (int)S[1].size());
    return 0;
}
