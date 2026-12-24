#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) {
            int x, y; scanf("%d %d", &x, &y); --x; --y;
            g[x].push_back(y); g[y].push_back(x);
        }
        vector<int> col(n, 0);
        queue<int> q;
        vector<char> inq(n, 0);
        auto bad = [&](int v) -> bool {
            int same = 0, c = col[v];
            for (int u : g[v]) if (col[u] == c) same++;
            return same >= 2;
        };
        auto pushif = [&](int v) {
            if (!inq[v] && bad(v)) { inq[v] = 1; q.push(v); }
        };
        for (int v = 0; v < n; v++) pushif(v);
        while (!q.empty()) {
            int v = q.front(); q.pop(); inq[v] = 0;
            int cnt[4] = {0, 0, 0, 0};
            for (int u : g[v]) cnt[col[u]]++;
            int c = col[v];
            if (cnt[c] < 2) continue;
            int nc = -1, best = 100;
            for (int d = 0; d < 4; d++) {
                if (d == c) continue;
                if (cnt[d] < best) { best = cnt[d]; nc = d; }
            }
            col[v] = nc;
            pushif(v);
            for (int u : g[v]) pushif(u);
        }
        string ans(n, 'a');
        for (int i = 0; i < n; i++) ans[i] = char('a' + col[i]);
        printf("%s\n", ans.c_str());
    }
    return 0;
}
