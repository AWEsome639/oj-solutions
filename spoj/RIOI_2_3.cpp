// RIOI_2_3 - Path of the righteous man
// Smallest number of apologies to go from (sx,sy) to (ex,ey) on a grid.
// Visiting a cell controlled by boss b apologizes once; later cells of the
// same boss cost 0. State = (x, y, apology mask of bosses already met).
// 0-1 BFS over states, boss values in [0,9].
#include <cstdio>
#include <deque>
#include <cstring>
#include <algorithm>
using namespace std;

const int INF = 1e9;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int N;
int A[55][55];
int dist[55][55][1 << 10];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d", &N);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                scanf("%d", &A[i][j]);
        int sx, sy, ex, ey;
        scanf("%d %d", &sx, &sy);
        scanf("%d %d", &ex, &ey);

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int m = 0; m < (1 << 10); ++m)
                dist[i][j][m] = INF;

    deque<int> dq;
    int startMask = 1 << A[sx][sy];
    // The starting cell itself is visited, so its boss counts as an apology.
    dist[sx][sy][startMask] = 1;
    dq.push_back((sx << 20) | (sy << 10) | startMask);

    while (!dq.empty()) {
        int code = dq.front(); dq.pop_front();
        int x = code >> 20;
        int y = (code >> 10) & 1023;
        int m = code & 1023;
        int d = dist[x][y][m];
        for (int k = 0; k < 4; ++k) {
            int nx = x + dx[k];
            int ny = y + dy[k];
            if (nx < 0 || nx >= N || ny < 0 || ny >= N) continue;
            int b = A[nx][ny];
            int nm = m | (1 << b);
            int w = (m & (1 << b)) ? 0 : 1;
            if (d + w < dist[nx][ny][nm]) {
                dist[nx][ny][nm] = d + w;
                if (w == 0) dq.push_front((nx << 20) | (ny << 10) | nm);
                else dq.push_back((nx << 20) | (ny << 10) | nm);
            }
        }
    }

    int ans = INF;
    for (int m = 0; m < (1 << 10); ++m)
        ans = min(ans, dist[ex][ey][m]);
    printf("%d\n", ans);
    }
    return 0;
}
