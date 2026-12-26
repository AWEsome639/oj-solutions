#include <bits/stdc++.h>
using namespace std;

static char g[105][105];
static int dT[105][105], dJ[105][105];
static int qx[10005], qy[10005];
static const int INF = 1000000000;

int main() {
    // SPOJ test data may have wrong m/n in the first line; read the actual
    // matrix rows until EOF and ignore any non-grid characters (spaces, CR, digits).
    vector<string> rows;
    string line;
    while (getline(cin, line)) {
        string r;
        for (char c : line)
            if (c == '.' || c == '#' || c == 'J' || c == 'T') r.push_back(c);
        if (!r.empty()) rows.push_back(r);
    }
    if (rows.empty()) return 0;
    int m = (int)rows.size();
    int n = (int)rows[0].size();
    int jx = 0, jy = 0, tx = 0, ty = 0;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n && j < (int)rows[i].size(); j++) {
            char c = rows[i][j];
            g[i][j] = c;
            if (c == 'J') { jx = i; jy = j; }
            else if (c == 'T') { tx = i; ty = j; }
        }
    }
    {

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                dT[i][j] = INF;
                dJ[i][j] = -1;
            }

        // BFS from Tom.
        int head = 0, tail = 0;
        dT[tx][ty] = 0;
        qx[tail] = tx; qy[tail] = ty; tail++;
        static const int dx[4] = {1, -1, 0, 0};
        static const int dy[4] = {0, 0, 1, -1};
        while (head < tail) {
            int x = qx[head], y = qy[head];
            head++;
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (g[nx][ny] == '#' || dT[nx][ny] != INF) continue;
                dT[nx][ny] = dT[x][y] + 1;
                qx[tail] = nx; qy[tail] = ny; tail++;
            }
        }

        // BFS from Jerry under deadline: arrive at v at time t requires t < dT[v].
        head = tail = 0;
        dJ[jx][jy] = 0;
        qx[tail] = jx; qy[tail] = jy; tail++;
        int bestAlive = dT[jx][jy];
        if (bestAlive >= INF) bestAlive = 0; // guarantee says this case won't occur
        bool escaped = false;
        int escTime = -1;
        while (head < tail && !escaped) {
            int x = qx[head], y = qy[head];
            head++;
            int t = dJ[x][y];
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (g[nx][ny] == '#' || dJ[nx][ny] != -1) continue;
                int nt = t + 1;
                if (nt >= dT[nx][ny]) continue; // Tom catches at or before arrival
                if (nx == 0 || nx == m - 1 || ny == 0 || ny == n - 1) {
                    escaped = true;
                    escTime = nt;
                    break;
                }
                dJ[nx][ny] = nt;
                qx[tail] = nx; qy[tail] = ny; tail++;
                if (dT[nx][ny] > bestAlive) bestAlive = dT[nx][ny];
            }
        }
        if (escaped) printf("J %d\n", escTime);
        else printf("T %d\n", bestAlive);
    }
    return 0;
}
