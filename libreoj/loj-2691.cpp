#include <bits/stdc++.h>
using namespace std;

const int LOG = 20;
int n, k;
int nxt[500005];
int comp[500005], pos[500005], len[500005], depth[500005], entry[500005];
int up[LOG][500005];
int state[500005]; // 0 unvisited, 1 visiting, 2 done
bool vis[500005];
vector<int> rev[500005];

int main() {
    scanf("%d %d", &n, &k);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &nxt[i]);
        rev[nxt[i]].push_back(i);
    }
    int cid = 0;
    for (int start = 1; start <= n; ++start) {
        if (state[start]) continue;
        vector<int> path;
        int u = start;
        while (state[u] == 0) {
            state[u] = 1;
            path.push_back(u);
            u = nxt[u];
        }
        if (state[u] == 1) {
            // new cycle found
            vector<int> cyc;
            bool on = false;
            for (int x : path) {
                if (x == u) on = true;
                if (on) cyc.push_back(x);
            }
            int L = cyc.size();
            for (int i = 0; i < L; ++i) {
                int v = cyc[i];
                comp[v] = cid; pos[v] = i; len[v] = L;
                depth[v] = 0; entry[v] = v; vis[v] = true;
            }
            // BFS reverse
            queue<int> q;
            for (int v : cyc) q.push(v);
            while (!q.empty()) {
                int x = q.front(); q.pop();
                for (int p : rev[x]) {
                    if (vis[p]) continue;
                    vis[p] = true;
                    comp[p] = cid; entry[p] = entry[x];
                    depth[p] = depth[x] + 1; pos[p] = pos[x]; len[p] = len[x];
                    q.push(p);
                }
            }
            cid++;
        }
        for (int x : path) state[x] = 2;
    }
    for (int i = 1; i <= n; ++i) up[0][i] = nxt[i];
    for (int j = 1; j < LOG; ++j)
        for (int i = 1; i <= n; ++i)
            up[j][i] = up[j-1][up[j-1][i]];

    auto lca = [&](int a, int b) -> int {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; ++j) if (diff >> j & 1) a = up[j][a];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j) {
            if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
        }
        return up[0][a];
    };

    while (k--) {
        int a, b; scanf("%d %d", &a, &b);
        if (comp[a] != comp[b]) { printf("-1 -1\n"); continue; }
        int l = lca(a, b);
        if (depth[l] == 0) {
            // LCA is on cycle: a and b belong to different trees
            int ca = entry[a], cb = entry[b];
            int da = depth[a], db = depth[b];
            int L = len[a];
            int d1 = (pos[ca] - pos[cb] + L) % L; // cb -> ca forward
            int d2 = (pos[cb] - pos[ca] + L) % L; // ca -> cb forward
            int x1 = da, y1 = db + d1;
            int x2 = da + d2, y2 = db;
            auto better = [&](int x, int y, int ox, int oy) -> bool {
                if (max(x, y) != max(ox, oy)) return max(x, y) < max(ox, oy);
                if (min(x, y) != min(ox, oy)) return min(x, y) < min(ox, oy);
                return x >= y;
            };
            int x = x1, y = y1;
            if (better(x2, y2, x, y)) { x = x2; y = y2; }
            printf("%d %d\n", x, y);
        } else {
            printf("%d %d\n", depth[a] - depth[l], depth[b] - depth[l]);
        }
    }
    return 0;
}
// Time: O((n+k) log n), Memory: O(n log n)
