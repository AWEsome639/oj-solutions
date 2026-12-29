#include <bits/stdc++.h>
using namespace std;

// LOJ 2613 NOIP2013 sliding block puzzle
// Precompute, for every free target cell u, the shortest blank movement
// between any two neighbours of u while u is blocked. Query state BFS over
// (target cell, blank direction) uses these precomputed transfers.

static int n, m, q;
static int g[35][35];
static int id[35][35];
static int F;
static vector<int> adj[905];
static int D[905][905];
static int ci[905], cj[905];
static int trans[905][4][4];
static int bfsDist[905], bfsStamp[905], stamp = 0;
static const int DX[4] = {-1, 1, 0, 0};
static const int DY[4] = {0, 0, -1, 1};
static const int OPP[4] = {1, 0, 3, 2};

// BFS from s over graph excluding `block`; returns distance to t (-1 unreachable).
static int bfsBlock(int s, int t, int block) {
    if (s == t) return 0;
    ++stamp;
    queue<int> Q;
    bfsDist[s] = 0; bfsStamp[s] = stamp;
    Q.push(s);
    while (!Q.empty()) {
        int u = Q.front(); Q.pop();
        if (u == t) return bfsDist[t];
        for (int v : adj[u]) {
            if (v == block) continue;
            if (bfsStamp[v] != stamp) {
                bfsStamp[v] = stamp;
                bfsDist[v] = bfsDist[u] + 1;
                Q.push(v);
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> q;
    F = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            cin >> g[i][j];
            id[i][j] = g[i][j] ? F++ : -1;
        }

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            if (!g[i][j]) continue;
            int u = id[i][j];
            ci[u] = i; cj[u] = j;
            for (int d = 0; d < 4; ++d) {
                int ni = i + DX[d], nj = j + DY[d];
                if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
                if (!g[ni][nj]) continue;
                adj[u].push_back(id[ni][nj]);
            }
        }

    // Static all-pairs shortest paths on free cells.
    for (int s = 0; s < F; ++s) {
        for (int v = 0; v < F; ++v) D[s][v] = -1;
        D[s][s] = 0;
        queue<int> Q; Q.push(s);
        while (!Q.empty()) {
            int u = Q.front(); Q.pop();
            for (int v : adj[u])
                if (D[s][v] == -1) {
                    D[s][v] = D[s][u] + 1;
                    Q.push(v);
                }
        }
    }

    // Precompute transfers: target at u, blank moves between neighbours kd and
    // ld of u, blocked at u.
    for (int u = 0; u < F; ++u)
        for (int kd = 0; kd < 4; ++kd)
            for (int ld = 0; ld < 4; ++ld) trans[u][kd][ld] = -1;

    for (int u = 0; u < F; ++u) {
        int ui = ci[u], uj = cj[u];
        for (int kd = 0; kd < 4; ++kd) {
            int ki = ui + DX[kd], kj = uj + DY[kd];
            if (ki < 1 || ki > n || kj < 1 || kj > m || !g[ki][kj]) continue;
            int ks = id[ki][kj];
            for (int ld = 0; ld < 4; ++ld) {
                int li = ui + DX[ld], lj = uj + DY[ld];
                if (li < 1 || li > n || lj < 1 || lj > m || !g[li][lj]) continue;
                int lt = id[li][lj];
                trans[u][kd][ld] = bfsBlock(ks, lt, u);
            }
        }
    }

    while (q--) {
        int ex, ey, sx, sy, tx, ty;
        cin >> ex >> ey >> sx >> sy >> tx >> ty;
        int S = id[sx][sy], E = id[ex][ey], T = id[tx][ty];
        if (S == T) { cout << 0 << '\n'; continue; }

        vector<int> dist(F * 4, -1);
        queue<int> Q;

        // Initial: blank E -> neighbour v of S (blocked at S), then swap.
        for (int d = 0; d < 4; ++d) {
            int ni = sx + DX[d], nj = sy + DY[d];
            if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
            if (!g[ni][nj]) continue;
            int v = id[ni][nj];
            int pl = bfsBlock(E, v, S);
            if (pl < 0) continue;
            int nst = v * 4 + OPP[d];
            dist[nst] = pl + 1;
            Q.push(nst);
        }

        int ans = INT_MAX;
        while (!Q.empty()) {
            int st = Q.front(); Q.pop();
            int u = st / 4, dir = st % 4;
            if (u == T) { ans = min(ans, dist[st]); continue; }

            int wi = ci[u] + DX[dir], wj = cj[u] + DY[dir];
            int w = (wi >= 1 && wi <= n && wj >= 1 && wj <= m && g[wi][wj]) ? id[wi][wj] : -1;
            if (w < 0) continue;

            for (int d = 0; d < 4; ++d) {
                int ni = ci[u] + DX[d], nj = cj[u] + DY[d];
                if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
                if (!g[ni][nj]) continue;
                int v = id[ni][nj];

                int pl = trans[u][dir][d];
                if (pl < 0) continue;

                int nst = v * 4 + OPP[d];
                int nd = dist[st] + pl + 1;
                if (dist[nst] == -1 || nd < dist[nst]) {
                    dist[nst] = nd;
                    Q.push(nst);
                }
            }
        }
        cout << (ans == INT_MAX ? -1 : ans) << '\n';
    }
    return 0;
}
