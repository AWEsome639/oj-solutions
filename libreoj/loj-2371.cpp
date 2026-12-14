#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int> > adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> leaf;
    for (int u = 1; u <= n; u++) {
        if (adj[u].size() == 1) leaf.push_back(u);
    }
    int k = (int)leaf.size();
    vector<pair<int, int> > ans;
    for (int i = 0; i < k / 2; i++) {
        ans.push_back(make_pair(leaf[i], leaf[i + k / 2]));
    }
    if (k % 2 == 1) ans.push_back(make_pair(leaf[k - 1], leaf[0]));
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) {
        printf("%d %d\n", ans[i].first, ans[i].second);
    }
    return 0;
}
// Time: O(n), Memory: O(n)
