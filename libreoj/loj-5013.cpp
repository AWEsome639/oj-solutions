#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<char> covered(n + 1, 0);
    vector<int> towers;
    for (int v = 1; v <= n; v++) {
        if (covered[v]) continue;
        towers.push_back(v);
        queue<pair<int, int>> q;
        q.push({v, 0});
        covered[v] = 1;
        while (!q.empty()) {
            pair<int, int> cur = q.front(); q.pop();
            int u = cur.first, d = cur.second;
            if (d == 2) continue;
            for (int w : g[u]) {
                if (!covered[w]) {
                    covered[w] = 1;
                    q.push({w, d + 1});
                } else if (d + 1 <= 2) {
                    q.push({w, d + 1});
                }
            }
        }
    }
    printf("%d\n", (int)towers.size());
    for (int i = 0; i < (int)towers.size(); i++)
        printf("%d%c", towers[i], i + 1 == (int)towers.size() ? '\n' : ' ');
    return 0;
}
// Time: O(n + m), Memory: O(n + m)
