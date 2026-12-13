#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<int> d;

int bfs(int s) {
    fill(d.begin(), d.end(), 0);
    queue<int> q;
    d[s] = 1;
    q.push(s);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        for (int y : adj[x]) {
            if (d[y] == 0) {
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    int tot = 0;
    for (int i = 1; i <= n; i++) {
        if (d[i] == 0) return -1;
        tot += d[i];
    }
    return tot;
}

int main() {
    scanf("%d", &n);
    adj.assign(n + 1, {});
    d.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; j++) {
            int y;
            scanf("%d", &y);
            adj[y].push_back(i);
        }
    }
    int ans = INT_MAX;
    for (int i = 1; i <= n; i++) {
        int tot = bfs(i);
        if (tot >= 0) ans = min(ans, tot);
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n(n+E)), Memory: O(n+E)
