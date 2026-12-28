#include <bits/stdc++.h>
using namespace std;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};
const int opp[4] = {1, 0, 3, 2};
int comp[105][105];
int qx[10005], qy[10005];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<string> g(n);
        int Mx = -1, My = -1, Px = -1, Py = -1, Kx = -1, Ky = -1;
        for (int i = 0; i < n; ++i) {
            cin >> g[i];
            for (int j = 0; j < m; ++j) {
                if (g[i][j] == 'M') { Mx = i; My = j; }
                if (g[i][j] == 'P') { Px = i; Py = j; }
                if (g[i][j] == 'K') { Kx = i; Ky = j; }
            }
        }
        int cells = n * m;
        vector<array<array<char, 4>, 4>> reach(cells);
        vector<char> reachDone(cells, 0);
        auto computeReach = [&](int px, int py) {
            int id = px * m + py;
            if (reachDone[id]) return;
            reachDone[id] = 1;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j) comp[i][j] = -1;
            int nbr[4];
            int cid = 0;
            for (int a = 0; a < 4; ++a) {
                int ax = px + dx[a], ay = py + dy[a];
                if (ax < 0 || ax >= n || ay < 0 || ay >= m || g[ax][ay] == 'S') { nbr[a] = -1; continue; }
                if (comp[ax][ay] != -1) { nbr[a] = comp[ax][ay]; continue; }
                ++cid;
                comp[ax][ay] = cid;
                int head = 0, tail = 0;
                qx[tail] = ax; qy[tail] = ay; ++tail;
                while (head < tail) {
                    int x = qx[head], y = qy[head]; ++head;
                    for (int d = 0; d < 4; ++d) {
                        int tx = x + dx[d], ty = y + dy[d];
                        if (tx < 0 || tx >= n || ty < 0 || ty >= m) continue;
                        if (tx == px && ty == py) continue;
                        if (g[tx][ty] == 'S') continue;
                        if (comp[tx][ty] != -1) continue;
                        comp[tx][ty] = cid;
                        qx[tail] = tx; qy[tail] = ty; ++tail;
                    }
                }
                nbr[a] = cid;
            }
            for (int a = 0; a < 4; ++a)
                for (int b = 0; b < 4; ++b)
                    reach[id][a][b] = (nbr[a] != -1 && nbr[a] == nbr[b]) ? 1 : 0;
        };
        // initial reachability of keeper M avoiding P and S
        vector<char> visM(cells, 0);
        {
            int head = 0, tail = 0;
            qx[tail] = Mx; qy[tail] = My; ++tail;
            visM[Mx * m + My] = 1;
            while (head < tail) {
                int x = qx[head], y = qy[head]; ++head;
                for (int d = 0; d < 4; ++d) {
                    int tx = x + dx[d], ty = y + dy[d];
                    if (tx < 0 || tx >= n || ty < 0 || ty >= m) continue;
                    if (tx == Px && ty == Py) continue;
                    if (g[tx][ty] == 'S') continue;
                    if (visM[tx * m + ty]) continue;
                    visM[tx * m + ty] = 1;
                    qx[tail] = tx; qy[tail] = ty; ++tail;
                }
            }
        }
        vector<int> dist(cells * 4, -1);
        queue<int> q;
        for (int k = 0; k < 4; ++k) {
            int nx = Px + dx[k], ny = Py + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (g[nx][ny] == 'S') continue;
            if (visM[nx * m + ny]) {
                int st = (Px * m + Py) * 4 + k;
                dist[st] = 0;
                q.push(st);
            }
        }
        int ans = -1;
        while (!q.empty()) {
            int st = q.front(); q.pop();
            int side = st & 3;
            int id = st >> 2;
            int px = id / m, py = id % m;
            int dcur = dist[st];
            if (px == Kx && py == Ky) { ans = dcur; break; }
            computeReach(px, py);
            for (int d = 0; d < 4; ++d) {
                int targetSide = opp[d];
                if (!reach[id][side][targetSide]) continue;
                int destx = px + dx[d], desty = py + dy[d];
                if (destx < 0 || destx >= n || desty < 0 || desty >= m) continue;
                if (g[destx][desty] == 'S') continue;
                int nid = destx * m + desty;
                int nside = opp[d];
                int ns = nid * 4 + nside;
                if (dist[ns] == -1) {
                    dist[ns] = dcur + 1;
                    q.push(ns);
                }
            }
        }
        if (ans == -1) cout << "NO\n"; else cout << ans << "\n";
    }
    return 0;
}
