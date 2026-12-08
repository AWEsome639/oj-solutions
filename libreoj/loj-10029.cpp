#include <cstdio>
#include <cstring>
#include <queue>
using namespace std;

// 10029 「一本通 1.4 练习 1」棋盘游戏
// 4x4 棋盘上 8 黑 8 白，每步交换相邻两格的棋子，求初始 -> 目标的最少步数。
// 状态 = 16 位掩码（1 表示黑/1），相邻交换即把一对 "10" 变 "01"。
// 只有 C(16,8)=12870 个本质不同状态，直接 BFS 求最短路。
static int dist[1 << 16];
static const int dr[4] = {-1, 1, 0, 0};
static const int dc[4] = {0, 0, -1, 1};

int main() {
    char line[16];
    int start = 0, target = 0;
    for (int r = 0; r < 4; ++r) {
        if (scanf("%15s", line) != 1) return 0;
        for (int c = 0; c < 4; ++c)
            if (line[c] == '1') start |= 1 << (r * 4 + c);
    }
    for (int r = 0; r < 4; ++r) {
        if (scanf("%15s", line) != 1) return 0;
        for (int c = 0; c < 4; ++c)
            if (line[c] == '1') target |= 1 << (r * 4 + c);
    }
    memset(dist, -1, sizeof(dist));
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == target) break;
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c) {
                int a = r * 4 + c;
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr > 3 || nc < 0 || nc > 3) continue;
                    int b = nr * 4 + nc;
                    if (a > b) continue;               // 每条相邻边只枚举一次
                    if (((u >> a) & 1) == ((u >> b) & 1)) continue; // 同色交换无意义
                    int v = u ^ (1 << a) ^ (1 << b);   // 交换两格棋子
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
    }
    printf("%d\n", dist[target] < 0 ? -1 : dist[target]);
    return 0;
}
