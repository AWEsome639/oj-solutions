#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        static char ss[1000005], tt[1000005];
        scanf("%s", ss);
        scanf("%s", tt);
        vector<vector<int> > adj(n + 1);
        vector<int> deg(n + 1, 0);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            scanf("%d%d", &u, &v);
            adj[u].push_back(v);
            adj[v].push_back(u);
            deg[u]++;
            deg[v]++;
        }
        bool same = (strcmp(ss, tt) == 0);
        bool oneS = true;
        for (int i = 1; i < n; i++) if (ss[i] != ss[0]) { oneS = false; break; }
        bool altT = true;
        for (int i = 1; i < n; i++) if (tt[i] == tt[i - 1]) { altT = false; break; }
        int maxDeg = 0;
        for (int i = 1; i <= n; i++) maxDeg = max(maxDeg, deg[i]);

        bool ok = false;
        if (same) {
            ok = true;
        } else if (oneS || altT) {
            ok = false;
        } else if (maxDeg >= 3) {
            ok = true;
        } else {
            int ep = 1;
            for (int i = 1; i <= n; i++) if (deg[i] <= 1) { ep = i; break; }
            vector<int> path;
            int cur = ep, prev = -1;
            while (true) {
                path.push_back(cur);
                int nxt = -1;
                for (int v : adj[cur]) if (v != prev) { nxt = v; break; }
                if (nxt == -1) break;
                prev = cur;
                cur = nxt;
            }
            int rs = 1, rt = 1;
            for (int i = 1; i < (int)path.size(); i++) {
                if (ss[path[i]] != ss[path[i - 1]]) rs++;
                if (tt[path[i]] != tt[path[i - 1]]) rt++;
            }
            char sp = ss[path[0]], tp = tt[path[0]];
            if (sp == tp) ok = (rs >= rt);
            else ok = (rs > rt);
        }
        puts(ok ? "TAK" : "NIE");
    }
    return 0;
}
// Time: O(n), Memory: O(n)
