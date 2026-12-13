#include <bits/stdc++.h>
using namespace std;

const int MAXM = 105;
const int INF = 0x3f3f3f3f;

int m, n;
int board[MAXM][MAXM];              // -1 means colorless, 0 red, 1 yellow
int dist[MAXM][MAXM][2][2];         // [x][y][color we stand on][magic used here]
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

struct Node {
    int x, y, c, used, d;
    bool operator<(const Node &o) const { return d > o.d; }
};

int main() {
    if (scanf("%d %d", &m, &n) != 2) return 0;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= m; j++)
            board[i][j] = -1;
    for (int i = 0; i < n; i++) {
        int x, y, c;
        scanf("%d %d %d", &x, &y, &c);
        board[x][y] = c;
    }

    memset(dist, 0x3f, sizeof(dist));
    int startColor = board[1][1];   // guaranteed to be colored
    dist[1][1][startColor][0] = 0;

    priority_queue<Node> pq;
    Node s;
    s.x = 1; s.y = 1; s.c = startColor; s.used = 0; s.d = 0;
    pq.push(s);

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        if (cur.d != dist[cur.x][cur.y][cur.c][cur.used]) continue;
        for (int k = 0; k < 4; k++) {
            int nx = cur.x + dx[k];
            int ny = cur.y + dy[k];
            if (nx < 1 || nx > m || ny < 1 || ny > m) continue;
            if (board[nx][ny] != -1) {
                int nc = board[nx][ny];
                int w = (nc == cur.c) ? 0 : 1;
                int nd = cur.d + w;
                if (nd < dist[nx][ny][nc][0]) {
                    dist[nx][ny][nc][0] = nd;
                    Node t; t.x = nx; t.y = ny; t.c = nc; t.used = 0; t.d = nd;
                    pq.push(t);
                }
            } else {
                if (cur.used) continue;       // magic cannot be used twice in a row
                int nd = cur.d + 2;           // pay 2, color it the same, step in for free
                if (nd < dist[nx][ny][cur.c][1]) {
                    dist[nx][ny][cur.c][1] = nd;
                    Node t; t.x = nx; t.y = ny; t.c = cur.c; t.used = 1; t.d = nd;
                    pq.push(t);
                }
            }
        }
    }

    int ans = INF;
    for (int c = 0; c < 2; c++)
        for (int u = 0; u < 2; u++)
            if (dist[m][m][c][u] < ans) ans = dist[m][m][c][u];

    printf("%d\n", ans == INF ? -1 : ans);
    return 0;
}
