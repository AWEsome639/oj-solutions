#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int x; cin >> x;
        int n, m; cin >> n >> m;
        vector<string> g(n + 2);
        for (int i = 0; i < n + 2; i++) cin >> g[i];
        int sr = -1, sc = -1, gr = -1, gc = -1;
        for (int i = 0; i < n + 2; i++) {
            for (int j = 0; j < m; j++) {
                if (g[i][j] == 'F') { sr = i; sc = j; }
                if (g[i][j] == 'G') { gr = i; gc = j; }
            }
        }
        vector<unsigned long long> mask(n + 1, 0);
        vector<int> dir(n + 1, 0);
        for (int r = 1; r <= n; r++) {
            dir[r] = ((n - r) % 2 == 0) ? 1 : -1;
            for (int c = 0; c < m; c++) if (g[r][c] == 'X') mask[r] |= 1ULL << c;
        }
        auto occupied = [&](int r, int c, int tphase) -> bool {
            if (r <= 0 || r >= n + 1) return false;
            int d = dir[r];
            int orig = c - d * tphase;
            orig %= m;
            if (orig < 0) orig += m;
            return (mask[r] >> orig) & 1ULL;
        };
        int R = n + 2;
        int total = R * m * m;
        vector<int> dist(total, -1);
        auto id = [&](int r, int c, int ph) { return (r * m + c) * m + ph; };
        queue<int> q;
        int st = id(sr, sc, 0);
        dist[st] = 0;
        q.push(st);
        int answer = -1;
        const int dr[5] = {0, 0, -1, 1, 0};
        const int dc[5] = {0, 1, 0, 0, -1};
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            int d = dist[cur];
            int ph = cur % m;
            int tmp = cur / m;
            int c = tmp % m;
            int r = tmp / m;
            if (r == gr && c == gc) { answer = d; break; }
            if (d >= x) continue;
            int nph = ph + 1; if (nph == m) nph = 0;
            for (int k = 0; k < 5; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= R || nc < 0 || nc >= m) continue;
                // Can't move from curb directly? Rule allows any adjacent grid cell; staying too.
                if (occupied(nr, nc, nph)) continue;
                int nid = id(nr, nc, nph);
                if (dist[nid] == -1) {
                    dist[nid] = d + 1;
                    q.push(nid);
                }
            }
        }
        if (answer >= 0 && answer <= x) cout << "The minimum number of turns is " << answer << ".\n";
        else cout << "The problem has no solution.\n";
    }
    return 0;
}
