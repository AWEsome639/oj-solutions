#include <cstdio>
#include <vector>
#include <queue>
#include <string>

int main() {
    int H, W;
    if (scanf("%d %d", &H, &W) != 2) return 0;
    std::vector<std::string> g(H);
    char buf[128];
    for (int i = 0; i < H; ++i) { scanf("%127s", buf); g[i] = buf; }
    long long dots = 0;
    for (int i = 0; i < H; ++i) for (int j = 0; j < W; ++j) if (g[i][j] == '.') ++dots;
    std::vector<std::vector<int> > dist(H, std::vector<int>(W, -1));
    std::queue<std::pair<int,int> > q;
    dist[0][0] = 0; q.push(std::make_pair(0, 0));
    const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        std::pair<int,int> c = q.front(); q.pop();
        for (int k = 0; k < 4; ++k) {
            int nx = c.first + dx[k], ny = c.second + dy[k];
            if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
            if (g[nx][ny] == '#') continue;
            if (dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[c.first][c.second] + 1;
            q.push(std::make_pair(nx, ny));
        }
    }
    if (dist[H-1][W-1] == -1) { printf("-1\n"); return 0; }
    long long path = (long long)dist[H-1][W-1] + 1;
    printf("%lld\n", dots - path);
    return 0;
}
