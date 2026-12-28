#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int d;
    if (!(cin >> d)) return 0;
    while (d--) {
        int n, m;
        cin >> n >> m;
        int E = n + m;
        vector<set<int>> adj(n + 1);
        for (int i = 0; i < E; ++i) {
            int u, v;
            cin >> u >> v;
            if (u == v) continue;
            adj[u].insert(v);
            adj[v].insert(u);
        }

        vector<char> active(n + 1, 1);
        int activeCnt = n;
        vector<int> nxt(n + 1, 0), prv(n + 1, 0);
        if (n == 3) {
            // triangle
            nxt[1] = 2; prv[2] = 1; nxt[2] = 3; prv[3] = 2; nxt[3] = 1; prv[1] = 3;
        } else {
            queue<int> q;
            for (int i = 1; i <= n; ++i) if ((int)adj[i].size() == 2) q.push(i);
            vector<array<int,3>> removals; // (v, a, b)
            while (activeCnt > 3) {
                int v = -1;
                while (!q.empty()) {
                    int x = q.front(); q.pop();
                    if (active[x] && (int)adj[x].size() == 2) { v = x; break; }
                }
                if (v == -1) {
                    // fallback (should not happen for valid outerplanar polygon)
                    break;
                }
                auto it = adj[v].begin();
                int a = *it; ++it;
                int b = *it;
                active[v] = 0;
                activeCnt--;
                adj[a].erase(v);
                adj[b].erase(v);
                adj[v].clear();
                bool existed = adj[a].count(b) > 0;
                if (!existed) {
                    adj[a].insert(b);
                    adj[b].insert(a);
                }
                if ((int)adj[a].size() == 2) q.push(a);
                if ((int)adj[b].size() == 2) q.push(b);
                removals.push_back({v, a, b});
            }
            vector<int> rem;
            for (int i = 1; i <= n; ++i) if (active[i]) rem.push_back(i);
            // rem should be 3 and pairwise adjacent
            int a = rem[0], b = rem[1], c = rem[2];
            nxt[a] = b; prv[b] = a;
            nxt[b] = c; prv[c] = b;
            nxt[c] = a; prv[a] = c;
            for (int idx = (int)removals.size() - 1; idx >= 0; --idx) {
                int v = removals[idx][0], x = removals[idx][1], y = removals[idx][2];
                // insert v between x and y (x,y adjacent currently)
                if (nxt[x] == y) {
                    nxt[x] = v; prv[v] = x;
                    nxt[v] = y; prv[y] = v;
                } else if (nxt[y] == x) {
                    nxt[y] = v; prv[v] = y;
                    nxt[v] = x; prv[x] = v;
                } else {
                    // fallback: shouldn't happen
                    // search path? just insert after x
                    int ny = nxt[x];
                    nxt[x] = v; prv[v] = x; nxt[v] = ny; prv[ny] = v;
                }
            }
        }

        vector<int> order;
        int start = 1;
        int second = min(nxt[start], prv[start]);
        int dirNext = (nxt[start] == second);
        order.push_back(start);
        int cur = second, prev = start;
        while (cur != start) {
            order.push_back(cur);
            int nx;
            if (dirNext) {
                nx = nxt[cur];
            } else {
                nx = prv[cur];
            }
            prev = cur;
            cur = nx;
        }
        for (int i = 0; i < (int)order.size(); ++i) {
            if (i) cout << ' ';
            cout << order[i];
        }
        cout << '\n';
    }
    return 0;
}
