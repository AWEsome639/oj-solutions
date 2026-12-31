#include <cstdio>
#include <vector>
#include <deque>
#include <queue>
using namespace std;
static const int MAXN = 505;
static char g[MAXN][MAXN];
static int dist[MAXN][MAXN];
static int best[MAXN][MAXN];
int main(){
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) scanf("%s", g[i]);
    int INF = 1 << 29;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) dist[i][j] = INF;
    deque<int> q;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
        if (g[i][j] == '+'){ dist[i][j] = 0; q.push_back(i * m + j); }
    const int dx[4] = {1,-1,0,0}, dy[4] = {0,0,1,-1};
    while (!q.empty()){
        int cur = q.front(); q.pop_front();
        int x = cur / m, y = cur % m;
        for (int k = 0; k < 4; k++){
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
            if (dist[nx][ny] > dist[x][y] + 1){ dist[nx][ny] = dist[x][y] + 1; q.push_back(nx * m + ny); }
        }
    }
    int sx = -1, sy = -1, tx = -1, ty = -1;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++){
        if (g[i][j] == 'V'){ sx = i; sy = j; }
        if (g[i][j] == 'J'){ tx = i; ty = j; }
    }
    if (sx < 0 || tx < 0) return 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) best[i][j] = -1;
    priority_queue<pair<int,int> > pq;   // (bottleneck, cell)
    best[sx][sy] = dist[sx][sy];
    pq.push(make_pair(dist[sx][sy], sx * m + sy));
    while (!pq.empty()){
        pair<int,int> top = pq.top(); pq.pop();
        int b = top.first, cur = top.second;
        int x = cur / m, y = cur % m;
        if (b != best[x][y]) continue;
        if (x == tx && y == ty) break;
        for (int k = 0; k < 4; k++){
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
            int nb = b < dist[nx][ny] ? b : dist[nx][ny];
            if (nb > best[nx][ny]){ best[nx][ny] = nb; pq.push(make_pair(nb, nx * m + ny)); }
        }
    }
    printf("%d\n", best[tx][ty]);
    return 0;
}
