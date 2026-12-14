#include <bits/stdc++.h>
using namespace std;

map<vector<int>, int> canon;
int nextId = 1;

struct Tree {
    int n;
    vector<vector<int>> ch;
    vector<int> sz, cls;
    Tree(int n): n(n), ch(n + 1), sz(n + 1, 1), cls(n + 1, 0) {}
    void build(vector<int> p) {
        for (int i = 1; i <= n; i++) {
            if (p[i] == -1) continue;
            ch[p[i]].push_back(i);
        }
        for (int i = 1; i <= n; i++) if (p[i] == -1) dfs(i);
    }
    void dfs(int u) {
        vector<int> cs;
        for (int v : ch[u]) { dfs(v); sz[u] += sz[v]; cs.push_back(cls[v]); }
        sort(cs.begin(), cs.end());
        if (!canon.count(cs)) canon[cs] = nextId++;
        cls[u] = canon[cs];
    }
};

bool match(int u, int v, Tree &G, Tree &H) {
    if (G.cls[u] == H.cls[v]) return true;
    vector<int> unused = H.ch[v];
    for (int g : G.ch[u]) {
        int picked = -1;
        for (size_t i = 0; i < unused.size(); i++) {
            if (match(g, unused[i], G, H)) { picked = (int)i; break; }
        }
        if (picked != -1) unused.erase(unused.begin() + picked);
    }
    return unused.empty();
}

int main() {
    int C, T, k;
    scanf("%d %d %d", &C, &T, &k);
    while (T--) {
        int n1; scanf("%d", &n1);
        vector<int> p1(n1 + 1);
        for (int i = 1; i <= n1; i++) scanf("%d", &p1[i]);
        int n2; scanf("%d", &n2);
        vector<int> p2(n2 + 1);
        for (int i = 1; i <= n2; i++) scanf("%d", &p2[i]);
        Tree G(n1), H(n2);
        G.build(p1); H.build(p2);
        int root1 = -1, root2 = -1;
        for (int i = 1; i <= n1; i++) if (p1[i] == -1) root1 = i;
        for (int i = 1; i <= n2; i++) if (p2[i] == -1) root2 = i;
        printf("%s\n", match(root1, root2, G, H) ? "Yes" : "No");
    }
    return 0;
}
// Time: O((n1+n2) log n), Memory: O(n1+n2)
